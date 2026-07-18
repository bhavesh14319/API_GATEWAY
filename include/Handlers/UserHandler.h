#pragma once

#include "HttpRequest.h"
#include "HttpResponse.h"


class UserHandler{
    public:
        HttpResponse handle(const HttpRequest& request);
};