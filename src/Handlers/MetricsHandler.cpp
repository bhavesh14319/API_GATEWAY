#include "Handlers/MetricsHandler.h"
#include "Metrics/Metrics.h"
#include <nlohmann/json.hpp>

using json = nlohmann::json;

HttpResponse MetricsHandler::handle(const HttpRequest& request){

    
    Metrics& metrics =
        Metrics::getInstance();

    json body;

    body["totalRequests"] =
        metrics.getTotalRequests();

    body["successfulRequests"] =
        metrics.getSuccessfulRequest();

    body["failedRequests"] =
        metrics.getFailedRequests();

    body["activeConnections"] =
        metrics.getActiveConnections();

    body["uptimeSeconds"] =
        metrics.getUptimeSeconds();

    HttpResponse response;

    response.setStatusCode(200);

    response.addHeader(
        "Content-Type",
        "application/json");

    response.setBody(
        body.dump(4));

    return response;
}


