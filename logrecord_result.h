#pragma once
#include "logging.h"   // или "logging.cpp", но лучше вынести интерфейс в .h
#include <string>
#include <vector>
#include <utility>

// Структура для логирования результатов частотного анализа
struct LogRecordResult : public ILogRecord {
    char* date;
    std::string category;
    int numThreads;
    double executionTimeMs;
    std::string topWordsString;   // например, "word1: 45, word2: 38, ..."

    LogRecordResult(const std::string& category, int numThreads, double executionTimeMs,
                    const std::vector<std::pair<std::string, int>>& topWords);

    char* logFilename() override;
    char* logContent() override;
};