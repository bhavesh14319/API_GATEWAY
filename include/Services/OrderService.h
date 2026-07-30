#pragma once
#include "Models/Order.h"
#include "Services/ExchangeSimulator.h"
#include "Repository/OrderRepository.h"
#include <atomic>

class OrderService{
    public:

        explicit OrderService(OrderRepository& orderRepository);

        Order createOrder(const Order& order);
        OrderRepository& getOrderRepository(){
            return m_orderRepository;
        }

    private:
        static std::atomic<int> m_nextOrderId;
        ExchangeSimulator m_exchangeSimulator;
        OrderRepository& m_orderRepository;
};