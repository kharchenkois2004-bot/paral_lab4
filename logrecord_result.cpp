#include "logrecord_result.h"
#include <ctime>
#include <sstream>
#include <iomanip>

LogRecordResult::LogRecordResult(const std::string& category, int numThreads, double executionTimeMs,
                                 const std::vector<std::pair<std::string, int>>& topWords) {
    time_t now = time(0);
    tm* local_time = localtime(&now);
    // asctime возвращает строку с '\n', убираем его
    char* tmp = asctime(local_time);
    size_t len = strlen(tmp);
    if (len > 0 && tmp[len-1] == '\n') tmp[len-1] = '\0';
    date = new char[len+1];
    strcpy(date, tmp);

    this->category = category;
    this->numThreads = numThreads;
    this->executionTimeMs = executionTimeMs;

    std::ostringstream oss;
    for (size_t i = 0; i < topWords.size(); ++i) {
        if (i > 0) oss << ", ";
        oss << "\"" << topWords[i].first << "\": " << topWords[i].second;
    }
    topWordsString = oss.str();
}

char* LogRecordResult::logFilename() {
    const int bufSize = 128;
    char* filename = new char[bufSize];
    sprintf_s(filename, bufSize, "%s_%d.txt", category.c_str(), numThreads);
    return filename;
}

char* LogRecordResult::logContent() {
    const int bufSize = 4096;  // достаточно для всех топ-слов
    char* content = new char[bufSize];
    sprintf_s(content, bufSize,
              "%s\nCategory: %s\nThreads: %d\nExecution time: %.2f ms\nTop words:\n%s\n",
              date, category.c_str(), numThreads, executionTimeMs, topWordsString.c_str());
    return content;
}