#pragma once
#include "HttpRequest.h"
#include "HttpResponse.h"
#include "Handlers/HealthHandler.h"
#include "Handlers/OrderHandler.h"
#include "Handlers/UserHandler.h"
#include "Handlers/MetricsHandler.h"

class Router{
    public:

        Router(OrderHandler& orderHandler);
        HttpResponse route(const HttpRequest& request);
    
    private:
        HealthHandler m_healthHandler;
        OrderHandler& m_orderHandler;
        UserHandler m_userHandler;
        MetricsHandler m_metricsHandler;
    
};