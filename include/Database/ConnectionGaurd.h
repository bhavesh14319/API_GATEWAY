#pragma once
#include "Database/ConnectionPool.h"
#include "Database/DBMgr.h"


class ConnectionGuard
{
public:

    explicit ConnectionGuard(ConnectionPool& connectionPool);

    ~ConnectionGuard();

    ConnectionGuard(const ConnectionGuard&) = delete;

    ConnectionGuard& operator=(const ConnectionGuard&) = delete;

    DBMgr* operator->();

    DBMgr& operator*();

private:

    ConnectionPool& m_connectionPool;

    DBMgr* m_connection;
};