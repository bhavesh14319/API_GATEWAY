#pragma once

#include "Middlewares/InterfaceMiddleware.h"
#include <unordered_set>
#include <string>

class AuthMiddleware : public InterfaceMiddleware {
public:
    AuthMiddleware();
    bool process(HttpRequest& request, HttpResponse& response) override;

private:
    std::unordered_set<std::string> m_publicRoutes;
};

