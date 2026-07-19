#include "Middlewares/MiddlewareFactory.h"
#include "Middlewares/LoggerMiddeware.h"
#include "Middlewares/AuthMiddleware.h"
#include "Middlewares/RateLimiterMiddleware.h"

std::unique_ptr<InterfaceMiddleware> MiddlewareFactory::create(const std::string& middlewareName){

    if(middlewareName == "Logger"){
        return  std::make_unique<LoggerMiddleware>();
    }

    else if(middlewareName == "Auth"){
        return std::make_unique<AuthMiddleware>();
    }

    else if(middlewareName == "rateLimiter"){
        return std::make_unique<RateLimiterMiddleware>();
    }
    return nullptr;

}






