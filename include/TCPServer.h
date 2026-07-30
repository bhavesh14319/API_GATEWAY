#pragma once
#include "ThreadPool/ThreadPool.h"
#include "Router.h"
#include <arpa/inet.h>
#include <atomic>


class TCPServer{
public:
    explicit TCPServer(int port, Router& router) ;
    void start();
    void stop();

private:
    int m_port;
    int m_serverSocket;
    std::atomic<bool> m_isRunning;

    ThreadPool m_threadPool;
    Router& m_router;

    void createSocket();
    void bindSocket();
    void listenSocket();
    void acceptConnections();
    void handleClient(int clientSocket,sockaddr_in clientAddress);
};