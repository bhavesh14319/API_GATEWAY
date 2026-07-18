#include "TCPServer.h"
#include <sys/socket.h>
#include <arpa/inet.h>
#include <cstring>
#include <unistd.h>
#include <iostream>
#include "HttpParser.h"
#include "Router.h"

TCPServer::TCPServer(int port) : m_port(port), m_serverSocket(-1) {};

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

void TCPServer::acceptConnections()
{
    Router router;
    while (true)
    {
        int clientSocket = accept(m_serverSocket, nullptr, nullptr);

        if (clientSocket < 0)
        {
            std::cerr << "Accept failed\n";
            continue;
        }

        std::cout << "Client connected\n";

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

            std::cout << "Method " << req.method << std::endl;
            std::cout << "Path " << req.path << std::endl;
            std::cout << "Version " << req.version << std::endl;

            std::cout << std::endl;

            for (auto it : req.header)
            {
                std::cout << "Header: "<<  it.first << " " << it.second << std::endl;
            }

            std::cout <<"Body " << req.body << std::endl;

            response = router.route(req);
        }
        std::string res = response.serialize();

        send(
            clientSocket,
            res.c_str(),
            res.size(),
            0);

        std::cout << "Closing socket " << clientSocket << std::endl;
        close(clientSocket);
        std::cout << "Closed socket " << clientSocket << std::endl;
    }
}