#include "Middlewares/LoggerMiddeware.h"
#include <iostream>

bool LoggerMiddleware::process(HttpRequest& request, HttpResponse & response){

  std::cout
    << "[LOG] "
    << request.clientIp
    << " "
    << request.method
    << " "
    << request.path
    << std::endl;

    return true;

}


