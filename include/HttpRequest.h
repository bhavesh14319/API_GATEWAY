#pragma once

#include <string>
#include <unordered_map>
struct HttpRequest{
    std::string method;
    std::string path;
    std::string version;
    std::string clientIp;

    
    std::unordered_map<std::string,std::string> header;

    std::string body;
};