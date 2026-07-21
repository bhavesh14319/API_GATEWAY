#include <iostream>
#include "TCPServer.h"
#include <cstdlib>
#include <ctime>
#include <csignal>
#include "Config/config.h"

TCPServer* g_server= nullptr;


void signalHandler(int signal){

    if(g_server != nullptr){
        g_server->stop();
    }

}

int main(){

    // std::srand(std::time(nullptr));

    Config& config =
        Config::getInstance();

    if (!config.load(
            "../config/server.conf"))
    {
        std::cerr
            << "Failed to load config\n";

        return 1;
    }

    TCPServer server(config.getInstance().getPort());

    g_server = &server;

    signal(SIGINT,signalHandler);

    server.start();

   



    return 0;

}