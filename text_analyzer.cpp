#include "text_analyzer.h"
#include "stopwords.h"

#include <algorithm>
#include <cctype>
#include <sstream>
#include <regex>

static std::string removeLatex(const std::string& text) {
    // Удаляем команды вида \something{...} или \something[...]{...}
    std::string result = std::regex_replace(text, std::regex(R"(\\[a-zA-Z]+(?:\{[^}]*\}|\[[^\]]*\])?)"), " ");
    // Удаляем формулы $...$ и $$...$$
    result = std::regex_replace(result, std::regex(R"(\$[^\$]*\$)"), " ");
    result = std::regex_replace(result, std::regex(R"(\$\$[^\$]*\$\$)"), " ");
    // Удаляем фигурные скобки, оставшиеся после удаления команд
    result = std::regex_replace(result, std::regex("[{}]"), " ");
    // Сжимаем пробелы
    result = std::regex_replace(result, std::regex("\\s+"), " ");
    return result;
}

std::map<std::string, int> TextAnalyzer::countWords(const std::string& text) {
    std::map<std::string, int> freq;

    std::string cleaned = removeLatex(text);
    // Приводим к нижнему регистру
    std::string lowerText = text;
    std::transform(lowerText.begin(), lowerText.end(), lowerText.begin(), ::tolower);
    // Разбиваем на слова (разделители – небуквенные символы)
    std::regex wordRegex(R"([a-z]+(?:'[a-z]+)?)");
    auto words_begin = std::sregex_iterator(lowerText.begin(), lowerText.end(), wordRegex);
    auto words_end = std::sregex_iterator();
    for (auto it = words_begin; it != words_end; ++it) {
        std::string word = it->str();
        // Фильтрация стоп-слов и чисел (числа уже отсеяны regex)
        if (Stopwords::isStopWord(word)) continue;
        if (word.length() < 2) continue; // слишком короткие слова
        freq[word]++;
    }
    return freq;
}

std::vector<std::pair<std::string, int>> TextAnalyzer::getTopWords(const std::map<std::string, int>& wordCount, int topN) {
    std::vector<std::pair<std::string, int>> sorted(wordCount.begin(), wordCount.end());
    std::sort(sorted.begin(), sorted.end(),
              [](const auto& a, const auto& b) { return a.second > b.second; });
    if (sorted.size() > topN) sorted.resize(topN);
    return sorted;
}