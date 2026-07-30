#include "ThreadPool/ThreadPool.h"
#include <iostream>
#include "Logger/Logger.h"

ThreadPool::ThreadPool(size_t numberOfThreads) : m_shouldStop(false){

    for(size_t i=0; i<numberOfThreads;i++){
        m_workers.emplace_back(&ThreadPool::workerThread, this);
    }
}

ThreadPool::~ThreadPool(){
    Logger::getInstance().info("Stopping Thread Pool");
   
    {

        std::lock_guard<std::mutex> lock(m_mutex);

        m_shouldStop = true;
    }

    m_conditionVariable.notify_all();

    for(auto& worker : m_workers){
        worker.join();
    }
}



void ThreadPool::workerThread(){
    while(true){
        std::function<void()>task;

        {
            std::unique_lock<std::mutex> lock(m_mutex);

            m_conditionVariable.wait(
                lock,[this](){
                return !m_tasks.empty() || m_shouldStop;
            });

            if(m_shouldStop && m_tasks.empty()){
                return;
            }

            task = std::move(m_tasks.front());
            m_tasks.pop();
        }   

        task();


    }
}


void ThreadPool::enqueue(std::function<void()>task){

    std::lock_guard<std::mutex> lock(m_mutex);

    m_tasks.push(std::move(task));

    m_conditionVariable.notify_one();


}