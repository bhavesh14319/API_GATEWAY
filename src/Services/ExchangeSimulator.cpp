#include "Services/ExchangeSimulator.h"

#include <cstdlib>
#include <ctime>

Order ExchangeSimulator::processOrder(const Order &order)
{

    Order updatedOrder = order;

    int random = std::rand() % 100;

    if (random < 70)
    {
        updatedOrder.status = "ACCEPTED";
    }
    else if (random < 90)
    {
        updatedOrder.status = "FILLED";
    }
    else
    {
        updatedOrder.status ="REJECTED";
    }

    return updatedOrder;
}