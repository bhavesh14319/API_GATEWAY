#pragma once
#include <memory>
#include "Middlewares/InterfaceMiddleware.h"



// Middleware Factory will dynamically create the middleware objects based on name given


class MiddlewareFactory{
public:
    static std::unique_ptr<InterfaceMiddleware> create(const std::string& middlewareName);
};