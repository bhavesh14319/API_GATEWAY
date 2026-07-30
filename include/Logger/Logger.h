#pragma once
#include <string>
#include <fstream>
#include <mutex>


enum LogLevel{
    DEBUG,
    INFO,
    WARN,
    ERROR
};

class Logger{
    public:
        static Logger& getInstance();

        bool initialise(const std::string& fileName);

        void debug(const std::string& message);

        void info(const std::string& message);

        void warn(const std::string& message);

        void error(const std::string& message);

        Logger(const Logger&)=delete;
        Logger & operator=(const Logger&)= delete;

    private:
        Logger()=default;
        ~Logger();

        void Log(LogLevel level, const std::string& message);

        std::string getCurrentTimestamp()const;

        std::string getLogLevelString(LogLevel level)const;
    
    private:  
        std::ofstream m_file;
        std::mutex m_mutex;


};