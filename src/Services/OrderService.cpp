#include "Services/OrderService.h"


int OrderService::m_nextOrderId = 1000;

Order OrderService::createOrder(const Order& order){
    Order newOrder =order;

    newOrder.orderId = ++m_nextOrderId;
    newOrder.status = "OK";

    return newOrder;

}

