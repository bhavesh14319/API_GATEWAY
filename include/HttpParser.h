#include "HttpRequest.h"



class HttpParser {
public:
    static HttpRequest parseRequest(const std::string& request);
};

