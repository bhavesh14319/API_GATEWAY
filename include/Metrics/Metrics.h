#pragma once

#include <cstdint>
#include <atomic>
#include <chrono>

class Metrics{
public:
    static Metrics& getInstance();

    void initialise();
    void incrementTotalRequests();
    void incrementSuccessfulRequests();
    void incrementFailedRequests();
    void incrementActiveConnections();
    void decrementActiveConnections();

    uint64_t getTotalRequests() const;
    uint64_t getSuccessfulRequest() const;
    uint64_t getFailedRequests() const;
    uint64_t getActiveConnections() const;
    uint64_t getUptimeSeconds() const;

    Metrics(const Metrics & )= delete;

    Metrics& operator=(const Metrics&) = delete;

private:
    Metrics()=default;

private:
    std::atomic<uint64_t> m_totalRequest{0};

    std::atomic<uint64_t> m_totalSuccessfulRequests{0};

    std::atomic<uint64_t> m_totalFailedRequests{0};

    std::atomic<uint64_t> m_totalActiveConnections{0};


    std::chrono::steady_clock::time_point m_startTime;



};