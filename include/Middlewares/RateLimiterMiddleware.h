#pragma once

#include "Middlewares/InterfaceMiddleware.h"
#include <ctime>
#include <unordered_map>
#include <mutex>
#include "Config/config.h"

struct clientInfo{
    int reqCount;
    time_t windowStart;
}; 

class RateLimiterMiddleware : public InterfaceMiddleware{
public:
    
    RateLimiterMiddleware(int maxReq=Config::getInstance().getRateLimitMaxRequests(),int windoSec = Config::getInstance().getRateLimitWindowSeconds());

    bool process(HttpRequest& request, HttpResponse& response) override;

private:
    int m_maxReq;
    int m_windowSec;

    std::unordered_map<std::string, clientInfo> m_clients;

    std::mutex m_mutex;

};