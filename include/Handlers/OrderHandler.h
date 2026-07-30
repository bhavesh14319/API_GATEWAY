#pragma once

#include "HttpRequest.h"
#include "HttpResponse.h"
#include "Services/OrderService.h"

class OrderHandler{
     public:
        explicit OrderHandler(OrderService& orderService);

        HttpResponse handle(const HttpRequest& request);
        HttpResponse getAllOrders(const HttpRequest& request);
        HttpResponse getOrderById(int orderId);
  



    private:
        OrderService& m_orderService;
        
};