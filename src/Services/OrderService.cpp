#include "Services/OrderService.h"


std::atomic<int>OrderService::m_nextOrderId(1000);

Order OrderService::createOrder(const Order& order){
    Order newOrder =order;

    newOrder.orderId = m_nextOrderId++;
    
    newOrder = m_exchangeSimulator.processOrder(newOrder);

    m_orderRespository.save(newOrder);

    return newOrder;

}

