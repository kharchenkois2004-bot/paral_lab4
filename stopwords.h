#pragma once

#include <string>
#include <unordered_set>

class Stopwords {
public:
    static bool isStopWord(const std::string& word) {
        static const std::unordered_set<std::string> stops = {
            "a", "an", "and", "the", "of", "to", "in", "for", "on", "with",
            "by", "at", "from", "is", "are", "was", "were", "be", "been",
            "being", "have", "has", "had", "having", "do", "does", "did",
            "doing", "but", "or", "so", "for", "nor", "yet", "as", "like",
            "such", "this", "that", "these", "those", "it", "they", "we",
            "you", "he", "she", "it", "them", "their", "our", "your", "my",
            "her", "his", "its", "some", "any", "no", "not", "only", "own",
            "same", "than", "then", "too", "very", "just", "but", "do", "does",
            "did", "doing", "are", "were", "have", "has", "had", "having",
            "can", "between", "over", "near", "family", "designs", "using", 
            "based", "propose", "paper", "method", "result", "show", "however", 
            "therefore", "also", "may", "will", "can", "could", "would", "should", "which"
        };
        return stops.find(word) != stops.end();
    }
};