#include "HttpParser.h"
#include <iostream>
#include <sstream>



HttpRequest HttpParser::parseRequest(const std::string& request){
// 
//         GET / HTTP/1.1
//         User-Agent: PostmanRuntime/7.39.1
//         Accept: */*
//         Cache-Control: no-cache
//         Postman-Token: eea8ebb0-a864-48b8-a94d-6f1a8f4721a5
//         Host: localhost:8080
//         Accept-Encoding: gzip, deflate, br
//         Connection: keep-alive
//

        // std::cout << "Request: \n [" << request << "\n ]" << std::endl;

        HttpRequest httpRequest;
        std::istringstream requestStream(request);


        //storing the first three components of request line
        //GET / HTTP/1.1\n
        //method path version
        requestStream >> httpRequest.method;
        requestStream >> httpRequest.path;
        requestStream >> httpRequest.version;

        //now consume the \n of first line to go to second line in stream
       
        
        std::string line;
        std::getline(requestStream,line);

        while(std::getline(requestStream,line)){
            if(line.empty()|| line=="\r"){
                break;
            }

            size_t pos = line.find(':');

            if(pos != std::string::npos){
                std::string key = line.substr(0,pos);

                std::string value = line.substr(pos+1);

                if(!value.empty() && value[0]== ' '){
                    //removing leading spaces from header value
                    value.erase(0,1);
                }

                if(!value.empty() && value.back() == '\r'){
                    value.pop_back();
                }

                httpRequest.header[key]=value;

            }

        }

        std::ostringstream bodyStream;

        bodyStream << requestStream.rdbuf();

        httpRequest.body = bodyStream.str();





        return httpRequest;


}