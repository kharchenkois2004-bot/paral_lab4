#pragma once

#include <string>
#include <map>
#include <vector>
#include <utility>

class TextAnalyzer {
public:
    static std::map<std::string, int> countWords(const std::string& text);
    static std::vector<std::pair<std::string, int>> getTopWords(const std::map<std::string, int>& wordCount, int topN);
};