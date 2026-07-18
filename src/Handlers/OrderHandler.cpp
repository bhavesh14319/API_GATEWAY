#include "Handlers/OrderHandler.h"
#include <iostream>
#include "Models/Order.h"
#include <nlohmann/json.hpp>

using json = nlohmann::json;

HttpResponse OrderHandler::handle(const HttpRequest& request){
    HttpResponse response;
    std::cout <<"Handler Try Entry 0"<< std::endl;
    try
    {
        std::cout <<"Handler Try Entry 1"<< std::endl;

        std::cout<< "Request Body [ " << request.body  << "]"<< std::endl;

        json body = json::parse(request.body);
        std::cout <<"Handler Try Entry 2"<< std::endl;
        Order order;
        order.symbol = body["symbol"];
        order.price = body["price"];
        order.quantity = body["quantity"];
        order.orderType = body["orderType"];
        order.side = body["side"];
        std::cout <<"Handler Try Entry 3"<< std::endl;
        Order createdOrder = m_orderService.createOrder(order);
        std::cout <<"Handler Try Entry 4"<< std::endl;

        json result;

        result["orderId"]= createdOrder.orderId;
        result["status"] = createdOrder.status;

        response.addHeader( "Content-Type",
            "application/json");
        
        response.setBody(result.dump());
         std::cout <<"Handler Try Entry 5"<< std::endl;
    }
    catch(const std::exception& e)
    {
       
       response.setStatusCode(400);
       response.setBody("Invalid Request");

    }
    

    
    return response;
}