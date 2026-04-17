#include <iostream>
#include <chrono>
#include <windows.h>
#include <string>
#include <vector>

#include <curl/curl.h>

#include "utils.h"

// Список URL для обработки
const char* g_urls[] = {
    "https://arxiv.org/list?archive=physics&year=2020&month=all&submit=Go",
    "https://arxiv.org/list?archive=math&year=2020&month=all&submit=Go",
    "https://arxiv.org/list?archive=eess&year=2020&month=all&submit=Go"
};

const char* g_categories[] = { "physics", "math", "eess" };
const int g_num_categories = 3;

// Режим работы: если передан параметр --worker, значит это дочерний процесс
bool isWorkerMode(int argc, char* argv[]) {
    for (int i = 1; i < argc; ++i) {
        if (strcmp(argv[i], "--worker") == 0) return true;
    }
    return false;
}

// Запуск дочернего процесса для заданного URL и количества потоков
void runWorkerProcess(const char* url, const char* category, int numThreads) {
    char cmdLine[1024];
    sprintf_s(cmdLine, sizeof(cmdLine), "%s --worker %s %s %d",
              "main.exe", url, category, numThreads);

    STARTUPINFOA si = { sizeof(si) };
    PROCESS_INFORMATION pi;
    /*BOOL success = CreateProcessA(NULL, cmdLine, NULL, NULL, FALSE,
                                  CREATE_NO_WINDOW, NULL, NULL, &si, &pi);*/
    BOOL success = CreateProcessA(NULL, cmdLine, NULL, NULL, FALSE,
                                  0, NULL, NULL, &si, &pi);
    if (!success) {
        std::cerr << "Failed to create process for " << category << std::endl;
        return;
    }
    CloseHandle(pi.hThread);
    WaitForSingleObject(pi.hProcess, INFINITE);
    CloseHandle(pi.hProcess);
}

int main(int argc, char* argv[]) {

    curl_global_init(CURL_GLOBAL_ALL);

    // Режим дочернего процесса
    if (isWorkerMode(argc, argv)) {
        if (argc != 5) {
            std::cerr << "Usage: main.exe --worker <url> <category> <threads>" << std::endl;
            return 1;
        }
        const char* url = argv[2];
        const char* category = argv[3];
        int numThreads = atoi(argv[4]);
        return workerMain(url, category, numThreads);
    }

    // Режим родителя: запускаем с заданным количеством потоков (по умолчанию 2)
    int numThreads = 2;
    if (argc > 1) numThreads = atoi(argv[1]);

    std::cout << "=== Starting analysis with " << numThreads << " threads per process ===" << std::endl;
    auto startTime = std::chrono::high_resolution_clock::now();

    // Запускаем три дочерних процесса (по одному на категорию)
    for (int i = 0; i < g_num_categories; ++i) {
        runWorkerProcess(g_urls[i], g_categories[i], numThreads);
    }

    auto endTime = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double, std::milli> elapsed = endTime - startTime;
    std::cout << "Total execution time: " << elapsed.count() << " ms" << std::endl;

    curl_global_cleanup();
    return 0;
}