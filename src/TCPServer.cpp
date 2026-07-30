#include "TCPServer.h"
#include <sys/socket.h>
#include <arpa/inet.h>
#include <cstring>
#include <unistd.h>
#include <iostream>
#include "HttpParser.h"
#include "Router.h"
#include "Config/config.h"
#include "Logger/Logger.h"
#include "Metrics/Metrics.h"
#include "Middlewares/MiddlwareChain.h"
#include "Middlewares/MiddlewareFactory.h"
#include "Timer/RequestTimer.h"
#include "stdexcept"

MiddlewareChain m_middlewareChain;

void InitializeMiddleware()
{
    m_middlewareChain.addMiddleware(MiddlewareFactory::create("Logger"));
    m_middlewareChain.addMiddleware(MiddlewareFactory::create("Auth"));
    m_middlewareChain.addMiddleware(MiddlewareFactory::create("rateLimiter"));
}

TCPServer::TCPServer(int port, Router& router) : m_port(port), m_serverSocket(-1), m_threadPool(Config::getInstance().getThreadPoolSize()), m_isRunning(true), m_router(router) {
    InitializeMiddleware();
};

void TCPServer::stop(){

    Logger::getInstance().info("Stopping TCP Server");
   

    m_isRunning = false;
    close(m_serverSocket);
}

void TCPServer::start()
{
    createSocket();
    bindSocket();
    listenSocket();
    acceptConnections();
};

void TCPServer::createSocket()
{
    m_serverSocket = socket(AF_INET, SOCK_STREAM, 0);

    if (m_serverSocket < 0)
    {

        Logger::getInstance().error("Failed to create socket");
      
        exit(EXIT_FAILURE);
    }
}

void TCPServer::bindSocket()
{
    sockaddr_in serverAddr{};

    serverAddr.sin_family = AF_INET;
    serverAddr.sin_addr.s_addr = INADDR_ANY;
    serverAddr.sin_port = htons(m_port);

    int opt=1;

    if(setsockopt(m_serverSocket, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt)) < 0)
    {
        Logger::getInstance().error("Failed to set socket options");
       
        throw std::runtime_error("Failed to set socket options");
    }

    if (bind(
            m_serverSocket,
            reinterpret_cast<sockaddr *>(&serverAddr),
            sizeof(serverAddr)) < 0)
    {

        Logger::getInstance().error("Bind Failed");
       
        throw std::runtime_error("Bind Failed");
    }
}

void TCPServer::listenSocket()
{
    if (listen(m_serverSocket, 10) < 0)
    {
        Logger::getInstance().error("Listen Failed");
        exit(EXIT_FAILURE);
    }

    Logger::getInstance().info("Listening on port " + std::to_string(m_port));

   
}

void TCPServer::handleClient(int clientSocket,sockaddr_in clientAddress){

       
       Metrics::getInstance().incrementActiveConnections();
    
       
       Logger::getInstance().info("Client Connected..");

        char buffer[4096] = {};

        ssize_t bytesRead = recv(
            clientSocket,
            buffer,
            sizeof(buffer),
            0);

        HttpResponse response;
        if (bytesRead > 0)
        {
            
            
            HttpRequest req = HttpParser::parseRequest(buffer);
            RequestTimer t(req);
            
            req.clientIp = inet_ntoa(clientAddress.sin_addr);

            bool shouldProceed = m_middlewareChain.execute(req, response);

            Metrics::getInstance().incrementTotalRequests();

            if (!shouldProceed)
            {
                std::string serialize = response.serialize();
                send(
                    clientSocket,
                    serialize.c_str(),
                    serialize.size(),
                    0);
               
                Metrics::getInstance().incrementFailedRequests();
            }
            else
            {
                response = m_router.route(req);
                std::string res = response.serialize();

                

                send(
                    clientSocket,
                    res.c_str(),
                    res.size(),
                    0);
                
               
                if(response.getStatusCode()>=200 && response.getStatusCode()<400){
                    Metrics::getInstance().incrementSuccessfulRequests();
                }else{
                    Metrics::getInstance().incrementFailedRequests();
                }
                
               
            }
            t.setStatusCode(response.getStatusCode());
        }
         
        close(clientSocket);
        Metrics::getInstance().decrementActiveConnections();
        
}

void TCPServer::acceptConnections()
{
    sockaddr_in clientAddress;
    socklen_t clientAddressLength = sizeof(clientAddress);
   
    while (m_isRunning)
    {
        int clientSocket = accept(m_serverSocket, (sockaddr*) &clientAddress, &clientAddressLength);

        if (clientSocket < 0)
        {
            if(m_isRunning){
                 Logger::getInstance().error("Accept Failed");
            }else{
                 Logger::getInstance().info("TCP Server Stopped");
            }
           
            continue;
        }


        m_threadPool.enqueue([this,clientSocket,clientAddress](){
            handleClient(clientSocket,clientAddress);
        });


    }
}