#include "http_client.h"
#include <curl/curl.h>
#include <iostream>
#include <thread>
#include <chrono>

static size_t WriteCallback(void* contents, size_t size, size_t nmemb, std::string* output) {
    size_t totalSize = size * nmemb;
    output->append((char*)contents, totalSize);
    return totalSize;
}

std::string HttpClient::get(const std::string& url, int maxRetries) {
    for (int attempt = 0; attempt <= maxRetries; ++attempt) {
        CURL* curl = curl_easy_init();
        std::string response;
        if (curl) {
            curl_easy_setopt(curl, CURLOPT_URL, url.c_str());
            curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);
            curl_easy_setopt(curl, CURLOPT_WRITEDATA, &response);
            curl_easy_setopt(curl, CURLOPT_FOLLOWLOCATION, 1L);
            curl_easy_setopt(curl, CURLOPT_TIMEOUT, 60L);          // 60 секунд на весь запрос
            curl_easy_setopt(curl, CURLOPT_CONNECTTIMEOUT, 10L);   // 10 секунд на соединение
            curl_easy_setopt(curl, CURLOPT_USERAGENT, "Mozilla/5.0 (Windows NT 10.0; Win64; x64) AppleWebKit/537.36");
            curl_easy_setopt(curl, CURLOPT_SSL_VERIFYPEER, 0L);    // временно для теста
            curl_easy_setopt(curl, CURLOPT_SSL_VERIFYHOST, 0L);

            CURLcode res = curl_easy_perform(curl);
            curl_easy_cleanup(curl);

            if (res == CURLE_OK) {
                return response;
            } else {
                std::cerr << "Attempt " << attempt+1 << " failed for " << url << ": " << curl_easy_strerror(res) << std::endl;
                if (attempt < maxRetries) {
                    std::this_thread::sleep_for(std::chrono::seconds(2)); // пауза перед повторной попыткой
                }
            }
        } else {
            std::cerr << "curl_easy_init() failed" << std::endl;
            break;
        }
    }
    return "";
}