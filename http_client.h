#pragma once

#include <string>

class HttpClient {
public:
    //static std::string get(const std::string& url);

    static std::string get(const std::string& url, int maxRetries = 3);
};