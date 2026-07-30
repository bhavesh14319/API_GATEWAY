#include "Middlewares/AuthMiddleware.h"
#include "Config/config.h"

AuthMiddleware::AuthMiddleware(){
    m_publicRoutes.insert("/health");
    m_publicRoutes.insert("/metrics");
}

bool AuthMiddleware::process(HttpRequest& request, HttpResponse& response){

    if(m_publicRoutes.find(request.path) != m_publicRoutes.end()){
        return true;
    }

    auto it = request.header.find("Authorization");

    if(it==request.header.end()){
        response.setStatusCode(401);
        response.setBody("Missing Authorization Token");

        return false;
    }
    

    if(it->second != Config::getInstance().getAuthToken()){
         response.setStatusCode(401);
        response.setBody("Invalid Token");
        return false;


    }

    return true;

}

