#pragma once
#include "HttpRequest.h"
#include "HttpResponse.h"
#include "Handlers/HealthHandler.h"
#include "Handlers/OrderHandler.h"
#include "Handlers/UserHandler.h"

class Router{
    public:
        HttpResponse route(const HttpRequest& request);
    
    private:
        HealthHandler m_healthHandler;
        OrderHandler m_orderHandler;
        UserHandler m_userHandler;
    
};