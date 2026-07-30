cmake_minimum_required(VERSION 3.20)


project(CPP_API_GATEWAY)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include_directories(include)



add_executable(
    api_gateway
    src/main.cpp
    src/TCPServer.cpp
    src/HttpParser.cpp
    src/Router.cpp
    src/HttpResponse.cpp

    

    # Services
    src/Services/OrderService.cpp
    src/Services/ExchangeSimulator.cpp


    # Handlers
    src/Handlers/OrderHandler.cpp
    src/Handlers/HealthHandler.cpp
    src/Handlers/UserHandler.cpp
    src/Handlers/MetricsHandler.cpp

    #repository

    src/Repository/OrderRepository.cpp

    #Middlewares
    src/Middlewares/LoggerMiddleware.cpp
    src/Middlewares/AuthMiddleware.cpp
    src/Middlewares/RateLimiterMiddleware.cpp
    src/Middlewares/MiddlewareChain.cpp
    src/Middlewares/MiddlewareFactory.cpp
    src/ThreadPool/ThreadPool.cpp
    
    #config
    src/Config/config.cpp

    #Logger
    src/Logger/Logger.cpp

    #Metrics
    src/Metrics/Metrics.cpp

    #Timers
    src/Timer/RequestTimer.cpp

    #Database
    src/Database/DBMgr.cpp
    src/Database/ConnectionPool.cpp
    src/Database/ConnectionGaurd.cpp

)

find_package(PostgreSQL REQUIRED)

target_link_libraries(api_gateway PRIVATE PostgreSQL::PostgreSQL)