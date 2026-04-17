#include "html_parser.h"

#include <regex>
#include <algorithm>
#include <cctype>

/*std::vector<std::string> HtmlParser::extractArticleUrls(const std::string& html) {
    std::vector<std::string> urls;
    // Ищем ссылки вида /abs/xxxx.xxxx или /pdf/xxxx.xxxx*/
    //std::regex urlRegex(R"(href="([^"]*/(?:abs|pdf)/[^"]+)"?)", std::regex::icase);
    //std::regex urlRegex("href=\"([^\"]*/(?:abs|pdf)/[^\"]+)\"?", std::regex::icase);
    /*std::smatch match;
    std::string::const_iterator start = html.cbegin();
    while (std::regex_search(start, html.cend(), match, urlRegex)) {
        std::string relative = match[1].str();
        if (relative.find("http") == std::string::npos) {
            relative = "https://arxiv.org" + relative;
        }
        urls.push_back(relative);
        start = match[0].second;
    }
    // Удаляем дубликаты
    std::sort(urls.begin(), urls.end());
    urls.erase(std::unique(urls.begin(), urls.end()), urls.end());
    return urls;
}*/

std::vector<std::string> HtmlParser::extractArticleUrls(const std::string& html) {
    std::vector<std::string> urls;
    // Ищем ссылки вида /abs/xxxx.xxxx (не /pdf/)
    std::regex urlRegex(R"delim(href="([^"]*/abs/[^"]+)"?)delim", std::regex::icase);
    std::smatch match;
    std::string::const_iterator start = html.cbegin();
    while (std::regex_search(start, html.cend(), match, urlRegex)) {
        std::string relative = match[1].str();
        if (relative.find("http") == std::string::npos) {
            relative = "https://arxiv.org" + relative;
        }
        urls.push_back(relative);
        start = match[0].second;
    }
    // Удаляем дубликаты
    std::sort(urls.begin(), urls.end());
    urls.erase(std::unique(urls.begin(), urls.end()), urls.end());
    return urls;
}

std::string HtmlParser::extractAbstract(const std::string& articleHtml) {
    // Ищем блок <blockquote class="abstract mathjax"> или просто "abstract"
    std::regex abstractRegex(R"(<blockquote\s+class="abstract[^"]*"[^>]*>([\s\S]*?)</blockquote>)",
                             std::regex::icase);
    std::smatch match;
    if (std::regex_search(articleHtml, match, abstractRegex)) {
        std::string abstractBlock = match[1].str();
        // Удаляем HTML-теги внутри блока
        abstractBlock = std::regex_replace(abstractBlock, std::regex("<[^>]*>"), " ");
        // Удаляем лишние пробелы и переводы строк
        abstractBlock = std::regex_replace(abstractBlock, std::regex("\\s+"), " ");
        // Убираем префикс "Abstract:" (если есть)
        abstractBlock = std::regex_replace(abstractBlock, std::regex("^Abstract:\\s*", std::regex::icase), "");
        // Обрезаем пробелы по краям
        abstractBlock = std::regex_replace(abstractBlock, std::regex("^\\s+|\\s+$"), "");
        if (!abstractBlock.empty()) return abstractBlock;
    }

    // Fallback: ищем мета-тег citation_abstract (встроенный в <head>)
    std::regex metaRegex(R"delim(<meta\s+name="citation_abstract"\s+content="([^"]+)")delim", std::regex::icase);
    if (std::regex_search(articleHtml, match, metaRegex)) {
        std::string abstract = match[1].str();
        // Декодируем HTML-сущности (например, &#39; -> ')
        abstract = std::regex_replace(abstract, std::regex("&#39;"), "'");
        abstract = std::regex_replace(abstract, std::regex("&quot;"), "\"");
        abstract = std::regex_replace(abstract, std::regex("&amp;"), "&");
        return abstract;
    }

    return "";
}

/*std::string HtmlParser::extractAbstract(const std::string& articleHtml) {
    // Вариант 1: <blockquote class="abstract">
    std::regex abstractRegex1(R"(<blockquote\s+class="abstract"[^>]*>([\s\S]*?)</blockquote>)", 
                              std::regex::icase);
    std::smatch match;
    if (std::regex_search(articleHtml, match, abstractRegex1)) {
        std::string abstract = match[1].str();
        // Удаляем HTML-теги
        abstract = std::regex_replace(abstract, std::regex("<[^>]*>"), " ");
        abstract = std::regex_replace(abstract, std::regex("\\s+"), " ");
        // Удаляем лишние пробелы по краям
        abstract = std::regex_replace(abstract, std::regex("^\\s+|\\s+$"), "");
        if (!abstract.empty()) return abstract;
    }

    // Вариант 2: <div class="abstract">
    std::regex abstractRegex2(R"(<div\s+class="abstract"[^>]*>([\s\S]*?)</div>)", 
                              std::regex::icase);
    if (std::regex_search(articleHtml, match, abstractRegex2)) {
        std::string abstract = match[1].str();
        abstract = std::regex_replace(abstract, std::regex("<[^>]*>"), " ");
        abstract = std::regex_replace(abstract, std::regex("\\s+"), " ");
        abstract = std::regex_replace(abstract, std::regex("^\\s+|\\s+$"), "");
        if (!abstract.empty()) return abstract;
    }

    // Вариант 3: Поиск по тексту "Abstract" в любом блоке <p> или <div>
    std::regex abstractRegex3(R"(<p[^>]*>\s*<strong>Abstract</strong>\s*([\s\S]*?)</p>)", 
                              std::regex::icase);
    if (std::regex_search(articleHtml, match, abstractRegex3)) {
        std::string abstract = match[1].str();
        abstract = std::regex_replace(abstract, std::regex("<[^>]*>"), " ");
        abstract = std::regex_replace(abstract, std::regex("\\s+"), " ");
        abstract = std::regex_replace(abstract, std::regex("^\\s+|\\s+$"), "");
        if (!abstract.empty()) return abstract;
    }

    // Вариант 4: Любой блок, содержащий слово "Abstract" и следующий текст до следующего блока
    std::regex abstractRegex4(R"(Abstract\s*</strong>\s*([^<]+(?:<[^>]+>[^<]*)*))", 
                              std::regex::icase);
    if (std::regex_search(articleHtml, match, abstractRegex4)) {
        std::string abstract = match[1].str();
        abstract = std::regex_replace(abstract, std::regex("<[^>]*>"), " ");
        abstract = std::regex_replace(abstract, std::regex("\\s+"), " ");
        abstract = std::regex_replace(abstract, std::regex("^\\s+|\\s+$"), "");
        if (!abstract.empty()) return abstract;
    }

    return "";
}*/