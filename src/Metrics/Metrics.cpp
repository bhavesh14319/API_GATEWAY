#include "Metrics/Metrics.h"

Metrics& Metrics::getInstance(){
    static Metrics instance;
    return instance;
}

void Metrics::initialise(){
    m_totalRequest = 0;
    m_totalSuccessfulRequests = 0;
    m_totalFailedRequests = 0;
    m_totalActiveConnections = 0;

    m_startTime = std::chrono::steady_clock::now();
}

void Metrics::incrementTotalRequests(){
    ++m_totalRequest;
}


void Metrics::incrementSuccessfulRequests(){
    ++m_totalSuccessfulRequests;
}

void Metrics::incrementActiveConnections(){
    ++m_totalActiveConnections;
}

void Metrics::incrementFailedRequests(){
    ++m_totalFailedRequests;
}

void Metrics::decrementActiveConnections(){
    if(m_totalActiveConnections>0){
        --m_totalActiveConnections;
    }
}

uint64_t Metrics::getTotalRequests() const{
    return m_totalRequest.load();
}

uint64_t Metrics::getFailedRequests() const{
    return m_totalFailedRequests.load();
}

uint64_t Metrics::getSuccessfulRequest() const{
    return m_totalSuccessfulRequests.load();
}

uint64_t Metrics::getActiveConnections() const{
    return m_totalActiveConnections.load();
}

uint64_t Metrics::getUptimeSeconds() const{
    auto now = std::chrono::steady_clock::now();

    return std::chrono::duration_cast<std::chrono::seconds> (now-m_startTime).count();
}