#pragma once
#include <string>

class Order{
    public:

    int orderId;

    std::string symbol;

    std::string side;

    int quantity;

    double price;

    std::string orderType;

    std::string status;
};