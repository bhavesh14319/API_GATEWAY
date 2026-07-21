#pragma once

#include <string>
#include <unordered_map>

class Config
{
public:

    static Config& getInstance();

    bool load(const std::string& path);

    int getPort() const;

    int getThreadPoolSize() const;

    int getRateLimitMaxRequests() const;

    int getRateLimitWindowSeconds() const;

    std::string getAuthToken() const;

private:

    Config() = default;

private:

    std::unordered_map<
        std::string,
        std::string
    > m_config;
};