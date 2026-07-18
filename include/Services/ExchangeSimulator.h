#pragma once

#include "Models/Order.h"

class ExchangeSimulator
{
public:

    Order processOrder(
        const Order& order);
};