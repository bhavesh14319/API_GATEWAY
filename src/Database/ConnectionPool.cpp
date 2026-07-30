#include "Database/ConnectionPool.h"

ConnectionPool::ConnectionPool(
    std::size_t poolSize,
    const std::string& connectionString)
{
    for(std::size_t i = 0; i < poolSize; ++i)
    {
        m_connections.push_back(
            std::make_unique<DBMgr>(connectionString));

        m_availableConnections.push(
            m_connections.back().get());
    }
}

DBMgr* ConnectionPool::acquireConnection()
{
    std::unique_lock<std::mutex> lock(m_mutex);

    while(m_availableConnections.empty())
    {
        m_condition.wait(lock);
    }

    DBMgr* connection =
        m_availableConnections.front();

    m_availableConnections.pop();

    return connection;
}

void ConnectionPool::releaseConnection(
    DBMgr* connection)
{
    {
        std::lock_guard<std::mutex> lock(m_mutex);

        m_availableConnections.push(connection);
    }

    m_condition.notify_one();
}