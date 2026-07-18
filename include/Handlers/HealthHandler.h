#pragma once
#include "HttpRequest.h"
#include "HttpResponse.h"

class HealthHandler{
    public:
        HttpResponse handle(const HttpRequest& request);

};