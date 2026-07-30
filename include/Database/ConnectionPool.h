#pragma once
#include <condition_variable>
#include <memory>
#include <mutex>
#include <queue>
#include <string>
#include <vector>

#include "Database/DBMgr.h"

class ConnectionPool
{
public:

    ConnectionPool(std::size_t poolSize,
                   const std::string& connectionString);

    ~ConnectionPool() = default;

    DBMgr* acquireConnection();

    void releaseConnection(DBMgr* connection);

private:

    std::mutex m_mutex;

    std::condition_variable m_condition;

    std::queue<DBMgr*> m_availableConnections;

    std::vector<std::unique_ptr<DBMgr>> m_connections;
};
