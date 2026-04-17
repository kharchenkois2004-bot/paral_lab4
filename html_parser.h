#pragma once

#include <string>
#include <vector>

class HtmlParser {
public:
    static std::vector<std::string> extractArticleUrls(const std::string& html);
    static std::string extractAbstract(const std::string& articleHtml);
};