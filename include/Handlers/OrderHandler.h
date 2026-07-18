#pragma once

#include "HttpRequest.h"
#include "HttpResponse.h"
#include "Services/OrderService.h"

class OrderHandler{
     public:
        HttpResponse handle(const HttpRequest& request);


    private:
        OrderService m_orderService;
        
};