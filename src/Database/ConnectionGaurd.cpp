#include "Database/ConnectionGaurd.h"

ConnectionGuard::ConnectionGuard(ConnectionPool& connectionPool)
    : m_connectionPool(connectionPool),
      m_connection(nullptr)
{
    m_connection = m_connectionPool.acquireConnection();
}

ConnectionGuard::~ConnectionGuard()
{
    if (m_connection != nullptr)
    {
        m_connectionPool.releaseConnection(m_connection);
    }
}

DBMgr* ConnectionGuard::operator->()
{
    return m_connection;
}

DBMgr& ConnectionGuard::operator*()
{
    return *m_connection;
}