#include "Services/ExchangeSimulator.h"

#include <cstdlib>
#include <ctime>
#include <random>

Order ExchangeSimulator::processOrder(const Order &order)
{

    Order updatedOrder = order;

    thread_local std::mt19937 generator(std::random_device{}());

    std::uniform_int_distribution<int> distribution(0, 99);

    int random = distribution(generator);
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