#include "Handlers/UserHandler.h"
#include "Metrics/Metrics.h"
#include <nlohmann/json.hpp>

using json = nlohmann::json;

HttpResponse UserHandler::handle(const HttpRequest& request){
    HttpResponse response;
    response.setStatusCode(200);

    json body;

    body["status"] = "OK";
    body["message"] = "Sending All Users 👥";
    
    response.addHeader(
        "Content-Type",
        "application/json");

    response.setBody(body.dump());
    
    
    return response;
}