#include "Timer/RequestTimer.h"
#include <sstream>
#include <iomanip>
#include "Logger/Logger.h"

RequestTimer::RequestTimer(const HttpRequest& request):
    m_Request(request),
    m_statusCode(0),
    m_start(std::chrono::steady_clock::now())
{

}

void RequestTimer::setStatusCode(int code){
    m_statusCode = code;
}


RequestTimer::~RequestTimer(){
    auto end = std::chrono::steady_clock::now();
    auto elapsed =std::chrono::duration_cast<std::chrono::microseconds>(end - m_start);

    double elapsedMS = elapsed.count() / 1000.0;

    std::stringstream message;

    message
    << m_Request.method
    << " "
    << m_Request.path
    << "->"
    << m_statusCode
    << " completed in "
    << std::fixed
    << std::setprecision(3) 
    << elapsedMS
    << " ms"
    << std::endl;

    Logger::getInstance().info(message.str());
}