#include "Database/DBMgr.h"
#include <stdexcept>
#include "Logger/Logger.h"


DBMgr::DBMgr(const std::string& conninfo) {
    conn_ = PQconnectdb(conninfo.c_str());
    if (PQstatus(conn_) != CONNECTION_OK) {
        throw std::runtime_error("Connection to database failed: " + std::string(PQerrorMessage(conn_)));
    }

    Logger::getInstance().info("Database connection established successfully.");
}



DBMgr::~DBMgr() {
    if (conn_) {
        PQfinish(conn_);
    }
    Logger::getInstance().info("Database connection closed.");
}

PGconn* DBMgr::getConnection() const {
    return conn_;
}



