#pragma once
#include "HttpRequest.h"
#include <chrono>

class RequestTimer{
    public:
        RequestTimer(const HttpRequest& request);
        void setStatusCode(int code);
        ~RequestTimer();

    private:
        int m_statusCode = 0;
        const HttpRequest& m_Request;
        std::chrono::steady_clock::time_point m_start;
};