#include "Middlewares/LoggerMiddeware.h"
#include <iostream>
#include "Logger/Logger.h"
#include <sstream>

bool LoggerMiddleware::process(HttpRequest& request, HttpResponse & response){


  std::stringstream stream;

  stream << request.method
            << " "
            << request.path
            << std::endl;


  Logger::getInstance().info(
      stream.str()
  );

    return true;

}


