#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <thread>
#include <mutex>
#include <map>
#include <algorithm>
#include <chrono>
#include <sstream>
#include <regex>
#include <direct.h>

#include <curl/curl.h>

#include "http_client.h"
#include "html_parser.h"
#include "text_analyzer.h"
#include "utils.h"
#include "logrecord_result.h"

// Структура для сбора результатов от потоков
struct ArticleResult {
    std::string abstract;
};

// Функция, выполняемая в каждом потоке: загружает статью и извлекает аннотацию
void fetchArticle(const std::string& url, ArticleResult& result, std::mutex& mtx, int threadId) {
    std::string html = HttpClient::get(url);
    
    /*if (!html.empty()) {
        static std::mutex fileMutex;
        std::lock_guard<std::mutex> lock(fileMutex);
        static int counter = 0;
        std::ofstream debug("debug_article_" + std::to_string(counter++) + ".html");
        debug << html;
    }*/

    if (html.empty()) {
        std::lock_guard<std::mutex> lock(mtx);
        std::cerr << "[Thread " << threadId << "] Failed to load: " << url << std::endl;
        return;
    }
    std::string abstract = HtmlParser::extractAbstract(html);
    {
        std::lock_guard<std::mutex> lock(mtx);
        result.abstract = abstract;
    }

    if (abstract.empty()) {
        std::lock_guard<std::mutex> lock(mtx);
        std::cerr << "[Thread " << threadId << "] No abstract in: " << url << std::endl;
    }
}

// Основная функция рабочего процесса
int workerMain(const char* url, const char* category, int numThreads) {
    _mkdir("logs");
    _mkdir("results");

    std::cout << "[Process " << category << "] Starting with " << numThreads << " threads" << std::endl;
    //auto processStart = std::chrono::high_resolution_clock::now();

    curl_global_init(CURL_GLOBAL_ALL);

    // 1. Загрузка страницы каталога
    std::string catalogHtml = HttpClient::get(url);
    if (catalogHtml.empty()) {
        std::cerr << "[Process " << category << "] Failed to load catalog page" << std::endl;
        return 1;
    }

    // 2. Извлечение ссылок на статьи (первые 5-10 статей, но для полноты возьмём все)
    std::vector<std::string> articleUrls = HtmlParser::extractArticleUrls(catalogHtml);
    if (articleUrls.empty()) {
        std::cerr << "[Process " << category << "] No articles found" << std::endl;
        return 1;
    }
    // Ограничим количество статей для разумного времени выполнения (например, первые 20)
    //const size_t maxArticles = 20;
    const size_t maxArticles = 10;  // вместо 20, чтобы не было таймаутов

    if (articleUrls.size() > maxArticles) articleUrls.resize(maxArticles);
    std::cout << "[Process " << category << "] Found " << articleUrls.size() << " articles to process" << std::endl;
    
    // 3. Многопоточная загрузка статей и извлечение аннотаций
    auto processStart = std::chrono::high_resolution_clock::now();

    std::vector<ArticleResult> results(articleUrls.size());
    std::mutex mtx;
    std::vector<std::thread> threads;

    for (size_t i = 0; i < articleUrls.size(); ++i) {
        threads.emplace_back(fetchArticle, articleUrls[i], std::ref(results[i]), std::ref(mtx), i % numThreads);
        // Ограничиваем количество одновременно работающих потоков
        if (threads.size() >= numThreads || i == articleUrls.size() - 1) {
            for (auto& t : threads) if (t.joinable()) t.join();
            threads.clear();
        }
    }

    // 4. Объединение всех аннотаций в один текст
    std::string allText;
    for (const auto& res : results) {
        if (!res.abstract.empty()) {
            allText += res.abstract + " ";
        }
    }

    if (allText.empty()) {
        std::cerr << "[Process " << category << "] No abstracts collected" << std::endl;
        return 1;
    }

    // 5. Анализ текста: подсчёт слов, исключение стоп-слов, топ-N
    auto wordCount = TextAnalyzer::countWords(allText);
    auto topWords = TextAnalyzer::getTopWords(wordCount, 10); // топ-10 слов

    std::ofstream out(std::string("results/") + category + std::string("_result.txt"));
    out << "=== Results for " << category << " ===" << std::endl;
    for (const auto& [word, count] : topWords) {
        out << "\"" << word << "\" : " << count << std::endl;
    }
    out.close();

    // 6. Вывод результата
    std::cout << "\n=== Results for " << category << " ===" << std::endl;
    for (const auto& [word, count] : topWords) {
        std::cout << "\"" << word << "\" : " << count << std::endl;
    }
    std::cout << std::endl;

    auto processEnd = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double, std::milli> elapsed = processEnd - processStart;

    // Сохраняем лог
    LogRecordResult logRecord(category, numThreads, elapsed.count(), topWords);
    saveLog(logRecord, "logs");

    std::cout << "[Process " << category << "] Execution time: " << elapsed.count() << " ms" << std::endl;

    curl_global_cleanup();
    return 0;
}