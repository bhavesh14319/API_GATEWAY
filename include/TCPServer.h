#pragma once

class TCPServer{
    public:
        explicit TCPServer(int port);
        void start();

    private:
        int m_port;
        int m_serverSocket;

        void createSocket();
        void bindSocket();
        void listenSocket();
        void acceptConnections();
};