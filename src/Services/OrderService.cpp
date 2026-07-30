#include "Services/OrderService.h"

OrderService::OrderService(OrderRepository& orderRepository) : m_orderRepository(orderRepository) {}


std::atomic<int>OrderService::m_nextOrderId(1000);

Order OrderService::createOrder(const Order& order){
    Order newOrder =order;

    newOrder.orderId = m_nextOrderId++;
    
    newOrder = m_exchangeSimulator.processOrder(newOrder);

    m_orderRepository.save(newOrder);

    return newOrder;

}

