#include "logging.h"

#include <iostream>
#include <fstream>

#pragma once

/* Функция для сохранения логов файл
- logRecord - запись лога (наследник ILogRecord)
- directory - путь для сохранения логов */
int saveLog(ILogRecord &logRecord, const char *directory) {
    // Получаем имя и содержимое логов
    char *filename = logRecord.logFilename();
    const char *content = logRecord.logContent();

    // Составляем путь до файла лога
    const int bufSize = 256;
    char logFile[bufSize];

    sprintf_s(logFile, bufSize,
              "%s/%s",
              directory, filename);
    
    // Создаем файл для логов
    std::ofstream outfile (logFile, std::ios::out | std::ios::app);
    if (!outfile.is_open()) {
        std::cerr << "Error opening file!" << std::endl;
        return 1;
    }
    // Записываем в файл
    outfile << content << std::endl;
    // Закрываем файл
    outfile.close();
    delete[] filename;
    delete[] content;

    return 0;
}