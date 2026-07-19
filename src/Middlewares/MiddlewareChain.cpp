#include "Middlewares/MiddlwareChain.h"


void MiddlewareChain::addMiddleware(std::unique_ptr<InterfaceMiddleware> middleware){
    m_middlewares.push_back(std::move(middleware));
}


bool MiddlewareChain::execute( HttpRequest& request,  HttpResponse& response){
    for (auto& middleware: m_middlewares){
        bool shouldProceed = middleware->process(request,response);

        if(!shouldProceed){
            return false;
        }
    }

    return true;
}