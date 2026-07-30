#include "Logger/Logger.h"

#include <chrono>
#include <ctime>
#include <iomanip>
#include <sstream>
#include <thread>
#include <iostream>


Logger& Logger::getInstance(){
    static Logger instance;
    return instance;
}


Logger::~Logger(){
    if(m_file.is_open()){
        m_file.close();
    }
}

bool Logger::initialise(const std::string& fileName){
    std::lock_guard<std::mutex> lock(m_mutex);

    m_file.open(fileName,std::ios::out | std::ios::app);

    return m_file.is_open();
}


void Logger::debug(const std::string& message){
    Log(LogLevel::DEBUG, message);
}


void Logger::info(const std::string& message){
    Log(LogLevel::INFO, message);
}


void Logger::error(const std::string& message){
    Log(LogLevel::ERROR, message);
}

void Logger::warn(const std::string& message){
    Log(LogLevel::WARN, message);
}

void Logger::Log(LogLevel level, const std::string& message){

    std::lock_guard<std::mutex> lock(m_mutex);

    std::stringstream logstream;

    logstream << getCurrentTimestamp() 
             << " ["
             << getLogLevelString(level)
             << "] "
             << "TID["
             << std::this_thread::get_id()
             << "] "
             << message;

    std::cout<< logstream.str() << std::endl;

    if(m_file.is_open()){
        m_file << logstream.str() <<std::endl;

        m_file.flush();
    }



}

std::string Logger::getCurrentTimestamp() const
{
    using namespace std::chrono;

    auto now = system_clock::now();

    auto milliseconds =
        duration_cast<std::chrono::milliseconds>(
            now.time_since_epoch()) %
        1000;

    std::time_t currentTime =
        system_clock::to_time_t(now);

    std::tm localTime{};

#ifdef _WIN32
    localtime_s(&localTime, &currentTime);
#else
    localtime_r(&currentTime, &localTime);
#endif

    std::stringstream ss;

    ss << std::put_time(
              &localTime,
              "%Y-%m-%d %H:%M:%S")
       << "."
       << std::setw(3)
       << std::setfill('0')
       << milliseconds.count();

    return ss.str();
}

std::string Logger::getLogLevelString(
    LogLevel level) const
{
    switch (level)
    {
        case LogLevel::DEBUG:
            return "DEBUG";

        case LogLevel::INFO:
            return "INFO";

        case LogLevel::WARN:
            return "WARN";

        case LogLevel::ERROR:
            return "ERROR";

        default:
            return "UNKNOWN";
    }
}