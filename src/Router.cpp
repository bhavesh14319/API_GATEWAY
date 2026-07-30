#include "Router.h"
#include "Metrics/Metrics.h"
#include <iostream>

Router::Router(OrderHandler& orderHandler) : m_orderHandler(orderHandler) {}


HttpResponse Router::route(const HttpRequest& request){

    HttpResponse response;

    
    
    if(request.method == "GET" && request.path=="/health"){
        return m_healthHandler.handle(request);
        
        
    }
    else if(request.method == "POST" && request.path == "/order"){

    
      
        return m_orderHandler.handle(request);

    }

    else if(request.method == "GET" && request.path == "/orders"){
        return m_orderHandler.getAllOrders(request);
    }
    
    else if(request.method == "GET" && request.path == "/metrics"){
        
        return m_metricsHandler.handle(request);
    }

    else if(request.method == "GET" && request.path == "/users"){
        return m_userHandler.handle(request);
    }
    
    else if(request.method == "GET"){
        std::string prefix ="/order/";
        if(request.path.find(prefix)==0){
            std::string idString = request.path.substr(prefix.size());
            try{
                int orderId = std::stoi(idString);
                return m_orderHandler.getOrderById(orderId);
            }
            catch(std::invalid_argument&){
                response.setStatusCode(404);
                response.setBody("Invalid Argument");
                Metrics::getInstance().incrementFailedRequests();
                return response;
            }
            catch(std::out_of_range&){
                response.setStatusCode(404);
                response.setBody("Order Id out of range");
                Metrics::getInstance().incrementFailedRequests();
                return response;
            }
        }
    }



    response.setStatusCode(404);
    response.setBody("Endpoint Not Found :(");
    


    return response;

}