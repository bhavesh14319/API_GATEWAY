#pragma once
#include "Models/Order.h"
#include "Services/ExchangeSimulator.h"
#include "Repository/OrderRepository.h"

class OrderService{
    public:
        Order createOrder(const Order& order);
        OrderRepository getOrderRepository() const{
            return m_orderRespository;
        }

    private:
        static int m_nextOrderId;
        ExchangeSimulator m_exchangeSimulator;
        OrderRepository m_orderRespository;
};