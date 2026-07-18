#pragma once
#include "Models/Order.h"


class OrderService{
    public:
        Order createOrder(const Order& order);
    private:
        static int m_nextOrderId;
};