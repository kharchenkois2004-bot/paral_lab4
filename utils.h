#pragma once

#define CHECK(expr, msg) if (!(expr)) { std::cerr << msg << std::endl; exit(1); }

// Объявление функции, определённой в worker.cpp
int workerMain(const char* url, const char* category, int numThreads);