#pragma once
#include <unordered_map>
#include <vector>
#include "Models/Order.h"
#include <mutex>
#include "Database/DBMgr.h"
#include "Database/ConnectionPool.h"



class OrderRepository{
public:

    explicit OrderRepository(ConnectionPool& connectionPool) : dbConnectionPool(connectionPool) {};

    void save(const Order& order);

    Order getOrderById(int orderId) const; //const at the end of function declartion ensures that this function will not modify member varibales of class

    std::vector<Order> getAllOrders() const;

private:

    mutable std::mutex m_mutex;
    std::unordered_map<int,Order> m_orders;
    ConnectionPool& dbConnectionPool;


};