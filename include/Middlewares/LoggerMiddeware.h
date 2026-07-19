#pragma once

#include "Middlewares/InterfaceMiddleware.h"


class LoggerMiddleware : public InterfaceMiddleware{

public:
    bool process(HttpRequest& request, HttpResponse& response) override;


};