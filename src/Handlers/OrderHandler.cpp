#include "Handlers/OrderHandler.h"
#include <iostream>
#include "Models/Order.h"
#include "Metrics/Metrics.h"
#include <nlohmann/json.hpp>
#include "Logger/Logger.h"

using json = nlohmann::json;

OrderHandler::OrderHandler(OrderService &orderService) : m_orderService(orderService) {}

HttpResponse OrderHandler::handle(const HttpRequest &request)
{

    HttpResponse response;

    try
    {

        json body = json::parse(request.body);

        Order order;
        order.symbol = body["symbol"];
        order.price = body["price"];
        order.quantity = body["quantity"];
        order.orderType = body["orderType"];
        order.side = body["side"];

        Order createdOrder = m_orderService.createOrder(order);

        json result;

        result["orderId"] = createdOrder.orderId;
        result["status"] = createdOrder.status;

        response.addHeader("Content-Type",
                           "application/json");

        response.setBody(result.dump());
    }
    catch (const std::exception &e)
    {

        response.setStatusCode(400);
        response.setBody("Invalid Request");
    }

    return response;
}

HttpResponse OrderHandler::getAllOrders(const HttpRequest &request)
{

    HttpResponse response;

    std::vector<Order> orders;
    orders = m_orderService.getOrderRepository().getAllOrders();

    json result = json::array();

    for (auto order : orders)
    {
        json item;
        item["orderId"] = order.orderId;
        item["symbol"] = order.symbol;
        item["price"] = order.price;
        item["quantity"] = order.quantity;
        item["side"] = order.side;
        item["orderType"] = order.orderType;
        item["status"] = order.status;

        result.push_back(item);
    }

    response.addHeader("Content-Type", "application/json");

    response.setBody(result.dump());

    return response;
}

HttpResponse OrderHandler::getOrderById(int orderId)
{
     Order order;
    try
    {
        HttpResponse response;

       order = m_orderService.getOrderRepository().getOrderById(orderId);

        json result;
        response.addHeader("Content-Type", "application/json");

        if (order.orderId == 0)
        {
            std::string msg = "Order do not exist for order id " + std::to_string(orderId);
            result["message"] = msg;

            response.setBody(result.dump());

            return response;
        }

        result["orderId"] = order.orderId;
        result["symbol"] = order.symbol;
        result["price"] = order.price;
        result["quantity"] = order.quantity;
        result["status"] = order.status;
        result["orderType"] = order.orderType;
        result["side"] = order.side;

        response.setBody(result.dump());

        return response;
    }
    catch (const std::exception &e)
    { 
        std::cerr << "Exception: " << e.what() << std::endl;
        Logger::getInstance().error("Exception: " + std::string(e.what()));
       
        HttpResponse response;
        response.setStatusCode(404);
        response.setBody("Order not found");
        return response;
    }
}
