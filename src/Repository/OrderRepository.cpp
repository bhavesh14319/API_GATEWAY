#include "Repository/OrderRepository.h"
#include "Database/ConnectionGaurd.h"
#include <stdexcept>
#include <iostream>


void OrderRepository::save(const Order & order){

    std::lock_guard<std::mutex> lock(m_mutex);

    ConnectionGuard connectionGuard(dbConnectionPool);
    
   

    std::cout << "Saving order with connection: " << connectionGuard.operator->() << std::endl;

    const char* insertQuery =
        "INSERT INTO orders "
        "(orderid, symbol, quantity, price, side, ordertype, status) "
        "VALUES ($1, $2, $3, $4, $5, $6, $7);";

    std::string orderId = std::to_string(order.orderId);
    std::string quantity = std::to_string(order.quantity);
    std::string price = std::to_string(order.price);
  
    const char* paramValues[] =
    {
        orderId.c_str(),
        order.symbol.c_str(),
        quantity.c_str(),
        price.c_str(),
        order.side.c_str(),
        order.orderType.c_str(),
        order.status.c_str()
    };

    PGresult* result = PQexecParams(
        connectionGuard->getConnection(),
        insertQuery,
        7,
        nullptr,
        paramValues,
        nullptr,
        nullptr,
        0);

    if (PQresultStatus(result) != PGRES_COMMAND_OK)
    {
        std::string error = PQerrorMessage(connectionGuard->getConnection());

        PQclear(result); 

        throw std::runtime_error(error);
    }

    PQclear(result);

  


}


Order OrderRepository::getOrderById(int orderId) const{

    std::lock_guard<std::mutex> lock(m_mutex);

    ConnectionGuard connectionGuard(dbConnectionPool);


     std::cout << "getting order with connection: " << connectionGuard.operator->() << std::endl;
    

    const char* selectQuery =
        "SELECT orderid, symbol, quantity, price, side, ordertype,status "
        "FROM orders "
        "WHERE orderid = $1;";

    std::string orderIdStr = std::to_string(orderId);

    const char* paramValues[] =
    {
        orderIdStr.c_str()
    };

    PGresult* result = PQexecParams(
        connectionGuard->getConnection(),
        selectQuery,
        1,
        nullptr,
        paramValues,
        nullptr,
        nullptr,
        0);

    if (PQresultStatus(result) != PGRES_TUPLES_OK)
    {
        std::string error = PQerrorMessage(connectionGuard->getConnection());

        PQclear(result);

        throw std::runtime_error(error);
    }

    if (PQntuples(result) == 0)
    {
        PQclear(result);

        throw std::runtime_error("Order not found");
    

    }

    Order order;
    order.orderId = std::stoi(PQgetvalue(result, 0, PQfnumber(result, "orderid")));
    order.symbol = PQgetvalue(result, 0, PQfnumber(result, "symbol"));
    order.quantity = std::stoi(PQgetvalue(result, 0, PQfnumber(result, "quantity")));
    order.price = std::stod(PQgetvalue(result, 0, PQfnumber(result, "price")));
    order.side = PQgetvalue(result, 0, PQfnumber(result, "side"));
    order.orderType = PQgetvalue(result, 0, PQfnumber(result, "ordertype"));
    order.status = PQgetvalue(result, 0, PQfnumber(result, "status"));

    PQclear(result);


    return order;



}


std::vector<Order> OrderRepository::getAllOrders() const{

    std::lock_guard<std::mutex> lock(m_mutex);

    ConnectionGuard connectionGuard(dbConnectionPool);

     std::cout << "Getting orders with connection: " << connectionGuard.operator->() << std::endl;

      const char* selectQuery =
        "SELECT orderid, symbol, quantity, price, side, ordertype, status " 
        "FROM orders "
        "ORDER BY orderid;";

    PGresult* result = PQexecParams(
        connectionGuard->getConnection(),
        selectQuery,
        0,
        nullptr,
        nullptr,
        nullptr,
        nullptr,
        0);

    if (PQresultStatus(result) != PGRES_TUPLES_OK)
    {
        std::string error = PQerrorMessage(connectionGuard->getConnection());

        PQclear(result);

        throw std::runtime_error(error);
    }

    std::vector<Order> orders;

    int rowCount = PQntuples(result);

    orders.reserve(rowCount);

    for (int row = 0; row < rowCount; ++row)
    {
        Order order(
            std::stoi(PQgetvalue(result, row, PQfnumber(result, "orderid"))),
            PQgetvalue(result, row, PQfnumber(result, "symbol")),
            PQgetvalue(result, row, PQfnumber(result, "side")),
            std::stoi(PQgetvalue(result, row, PQfnumber(result, "quantity"))),
            std::stod(PQgetvalue(result, row, PQfnumber(result, "price"))),
            PQgetvalue(result, row, PQfnumber(result, "ordertype")));
            PQgetvalue(result, row, PQfnumber(result, "status"));             

        orders.push_back(order);
    }

    PQclear(result);


    return orders;
    

}




