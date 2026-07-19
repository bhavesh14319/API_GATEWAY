#pragma once

#include "HttpResponse.h"
#include "HttpRequest.h"

class InterfaceMiddleware{

public:
    virtual ~InterfaceMiddleware() = default;

    
    virtual bool process( HttpRequest& request,  HttpResponse& response) = 0;

};