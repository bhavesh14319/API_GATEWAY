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

HttpResponse OrderHandler::getAllOrders(const HttpRequest & request){

    HttpResponse response;

    std::vector<Order> orders;
    orders= m_orderService.getOrderRepository().getAllOrders();


    json result = json::array();

    for(auto order:orders){
        json item;
        item["orderId"]=order.orderId;
        item["symbol"]=order.symbol;
        item["price"]=order.price;
        item["quantity"]=order.quantity;
        item["side"]=order.side;
        item["orderType"]=order.orderType;
        item["status"]=order.status;

        result.push_back(item);
    }

    response.addHeader("Content-Type","application/json");

    response.setBody(result.dump());

    return response;

}


HttpResponse OrderHandler::getOrderById(int orderId){
    HttpResponse response;

    Order order= m_orderService.getOrderRepository().getOrderById(orderId);

    

    json result;
    response.addHeader("Content-Type","application/json");

    if(order.orderId==0){
        std::string msg="Order do not exist for order id " + std::to_string(orderId);
        result["message"] = msg;

        response.setBody(result.dump());

        return response;
    }



    result["orderId"]=order.orderId;
    result["symbol"]=order.symbol;
    result["price"]=order.price;
    result["quantity"]=order.quantity;
    result["status"]=order.status;
    result["orderType"]=order.orderType;
    result["side"]=order.side;

    

    response.setBody(result.dump());



    return response;


}
