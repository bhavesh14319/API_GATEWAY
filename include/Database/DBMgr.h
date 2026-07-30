#pragma once

#include <libpq-fe.h>
#include <string>

class DBMgr {
public:
    DBMgr(const std::string& conninfo);
    ~DBMgr();

    PGconn* getConnection() const;

private:
    PGconn* conn_ = nullptr;
};