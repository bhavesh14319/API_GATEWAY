#pragma once
#include <functional>
#include <thread>
#include <queue>
#include <mutex>
#include <condition_variable>


class ThreadPool{
public:
    ThreadPool(size_t noOfThreads);
    ~ThreadPool();

    void enqueue(std::function<void()> task);

private:
    void workerThread();

private:
    std::vector<std::thread> m_workers;
    std::queue<std::function<void()>> m_tasks;
    std::mutex m_mutex;
    std::condition_variable m_conditionVariable;
    bool m_shouldStop;

};