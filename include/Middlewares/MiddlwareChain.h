#pragma once

#include "Middlewares/InterfaceMiddleware.h"
#include <memory>
#include <vector>

class MiddlewareChain{

public:
    void addMiddleware(std::unique_ptr<InterfaceMiddleware> middleware);

    bool execute(HttpRequest & request,HttpResponse & response);


private:
    std::vector<std::unique_ptr<InterfaceMiddleware>> m_middlewares;
};