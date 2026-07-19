#include "Middlewares/MiddlewareFactory.h"
#include "Middlewares/LoggerMiddeware.h"
#include "Middlewares/AuthMiddleware.h"

std::unique_ptr<InterfaceMiddleware> MiddlewareFactory::create(const std::string& middlewareName){

    if(middlewareName == "Logger"){
        return  std::make_unique<LoggerMiddleware>();
    }

    else if(middlewareName == "Auth"){
        return std::make_unique<AuthMiddleware>();
    }
    return nullptr;

}






