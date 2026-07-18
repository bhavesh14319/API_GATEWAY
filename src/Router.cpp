#include "Router.h"
#include <iostream>


HttpResponse Router::route(const HttpRequest& request){

    HttpResponse response;
    
    if(request.method == "GET" && request.path=="/health"){
        
        return m_healthHandler.handle(request);
        
    }

    else if(request.method == "POST" && request.path == "/order"){
        std::cout << "entry in routing" << std::endl;
        return m_orderHandler.handle(request);

    }
    
    else if(request.method == "GET" && request.path == "/users"){
        return m_userHandler.handle(request);
    }


    response.setStatusCode(404);
        
    response.setBody("Endpoint Not Found :(");

    return response;

}