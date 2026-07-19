#include "Middlewares/RateLimiterMiddleware.h"

RateLimiterMiddleware::RateLimiterMiddleware(int maxReqCount, int winSec){
    m_maxReq = maxReqCount;
    m_windowSec = winSec;
}


bool RateLimiterMiddleware::process(HttpRequest& request, HttpResponse& response){

    std::lock_guard<std::mutex> lock(m_mutex);

    time_t currTime = time(nullptr);

    auto it  = m_clients.find(request.clientIp);

    if(it==m_clients.end()){
        clientInfo clientInfo;
        clientInfo.reqCount = 1;
        clientInfo.windowStart = currTime; 

        m_clients[request.clientIp] = clientInfo;

        return true;
    }

    clientInfo& clientInfo = it->second;

    if(currTime - clientInfo.windowStart >= m_windowSec){
        clientInfo.reqCount = 0;
        clientInfo.windowStart = currTime;
    }

    clientInfo.reqCount++;

    if(clientInfo.reqCount > m_maxReq) {
        response.setStatusCode(429);
        response.setBody("Too Many Requests");
        return false;
    }


    return true;


}