#pragma once

#include "HttpRequest.h"
#include "HttpResponse.h"

class MetricsHandler{
    public:
        HttpResponse handle(const HttpRequest& request);
};