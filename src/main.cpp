#include <iostream>
#include "TCPServer.h"
#include <cstdlib>
#include <ctime>
#include <csignal>
#include "Config/config.h"
#include "Logger/Logger.h"
#include "Metrics/Metrics.h"
#include "Database/DBMgr.h"
#include "Database/ConnectionPool.h"

TCPServer* g_server= nullptr;


void signalHandler(int signal){

    if(g_server != nullptr){
        g_server->stop();
    }

}

int main(){

    // std::srand(std::time(nullptr));

    try{
    Config& config =
        Config::getInstance();

    if (!config.load(
            "../config/server.conf"))
    {
        std::cerr
            << "Failed to load config\n";

        return 1;
    }

    Logger& logger = Logger::getInstance();

    if(!logger.initialise("../LOGS/server.log")){
        std::cerr << "Failed to initialise logger \n";
        return 1;

    }

    logger.info("Logger initalised successfully");


    Metrics& metrics = Metrics::getInstance();

    metrics.initialise();

    ConnectionPool connectionPool(
        5,
        "host=localhost port=5432 dbname=api_gateway user=money password=billion");


    OrderRepository orderRepository(connectionPool);

    OrderService orderService(orderRepository);

    OrderHandler orderHandler(orderService);

    Router router(orderHandler);

    TCPServer server(config.getInstance().getPort(),router);

    logger.info("Starting server on port " + std::to_string(config.getPort()) );

    g_server = &server;

    signal(SIGINT,signalHandler);

    server.start();
    }
    catch(std::exception& e){
        std::cerr << "Exception: " << e.what() << std::endl;
        Logger::getInstance().error("Exception: " + std::string(e.what()));
        return 1;
    }
   



    return 0;

}