#pragma once
#include "ThreadPool/ThreadPool.h"
#include "Router.h"
#include <arpa/inet.h>


class TCPServer{
public:
    explicit TCPServer(int port);
    void start();

private:
    int m_port;
    int m_serverSocket;

    ThreadPool m_threadPool;
    Router m_router;

    void createSocket();
    void bindSocket();
    void listenSocket();
    void acceptConnections();
    void handleClient(int clientSocket,sockaddr_in clientAddress);
};