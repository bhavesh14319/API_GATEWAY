#pragma once

#include "Middlewares/InterfaceMiddleware.h"

class RateLimiterMiddleware : public InterfaceMiddleware{
public:
    bool process(HttpRequest& request, HttpResponse& response) override;

};