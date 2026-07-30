#include "Handlers/HealthHandler.h"
#include "Metrics/Metrics.h"
#include <nlohmann/json.hpp>

using json = nlohmann::json;

HttpResponse HealthHandler::handle(const HttpRequest& request){
    HttpResponse response;

    json body;

    body["status"] = "healthy";
    body["message"] = "Health Ok ✅";
    
    response.addHeader(
        "Content-Type",
        "application/json");

    response.setStatusCode(200);

      response.setBody(
        body.dump());

    
    return response;
}