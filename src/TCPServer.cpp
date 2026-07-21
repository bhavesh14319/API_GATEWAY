#include "TCPServer.h"
#include <sys/socket.h>
#include <arpa/inet.h>
#include <cstring>
#include <unistd.h>
#include <iostream>
#include "HttpParser.h"
#include "Router.h"
#include "Config/config.h"

#include "Middlewares/MiddlwareChain.h"

#include "Middlewares/MiddlewareFactory.h"

MiddlewareChain m_middlewareChain;

void InitializeMiddleware()
{
    m_middlewareChain.addMiddleware(MiddlewareFactory::create("Logger"));
    m_middlewareChain.addMiddleware(MiddlewareFactory::create("Auth"));
    m_middlewareChain.addMiddleware(MiddlewareFactory::create("rateLimiter"));
}

TCPServer::TCPServer(int port) : m_port(port), m_serverSocket(-1),m_threadPool(Config::getInstance().getThreadPoolSize()),m_isRunning(true) {
    InitializeMiddleware();
};

void TCPServer::stop(){

    std::cout << "Stopping TCP Server" << std::endl;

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
        std::cerr << "Failed to create socket\n";
        exit(EXIT_FAILURE);
    }
}

void TCPServer::bindSocket()
{
    sockaddr_in serverAddr{};

    serverAddr.sin_family = AF_INET;
    serverAddr.sin_addr.s_addr = INADDR_ANY;
    serverAddr.sin_port = htons(m_port);

    if (bind(
            m_serverSocket,
            reinterpret_cast<sockaddr *>(&serverAddr),
            sizeof(serverAddr)) < 0)
    {
        std::cerr << "Bind failed\n";
        exit(EXIT_FAILURE);
    }
}

void TCPServer::listenSocket()
{
    if (listen(m_serverSocket, 10) < 0)
    {
        std::cerr << "Listen failed\n";
        exit(EXIT_FAILURE);
    }

    std::cout << "Listening on port " << m_port << '\n';
}

void TCPServer::handleClient(int clientSocket,sockaddr_in clientAddress){

       
        std::cout << "Client connected\n";

        std::cout << "Getting Processed By "  << std::this_thread::get_id() << std::endl;

        char buffer[4096] = {};

        ssize_t bytesRead = recv(
            clientSocket,
            buffer,
            sizeof(buffer),
            0);

        HttpResponse response;
        if (bytesRead > 0)
        {
            std::cout << "Received:\n";

            HttpRequest req = HttpParser::parseRequest(buffer);
            
            req.clientIp = inet_ntoa(clientAddress.sin_addr);

            bool shouldProceed = m_middlewareChain.execute(req, response);

            if (!shouldProceed)
            {
                std::string serialize = response.serialize();
                send(
                    clientSocket,
                    serialize.c_str(),
                    serialize.size(),
                    0);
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
            }
        }

        close(clientSocket);
        sleep(1);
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
            std::cerr << "Accept failed\n";
            continue;
        }


        m_threadPool.enqueue([this,clientSocket,clientAddress](){
            handleClient(clientSocket,clientAddress);
        });


    }
}