#include "Config/config.h"

#include <fstream>
#include <sstream>
#include <stdexcept>

Config& Config::getInstance()
{
    static Config instance;
    return instance;
}

bool Config::load(const std::string& path)
{
    std::ifstream file(path);

    if (!file.is_open())
    {
        return false;
    }

    std::string line;

    while (std::getline(file, line))
    {
        if (line.empty())
        {
            continue;
        }

        if (line[0] == '#')
        {
            continue;
        }

        size_t pos = line.find('=');

        if (pos == std::string::npos)
        {
            continue;
        }

        std::string key = line.substr(0, pos);

        std::string value = line.substr(pos + 1);

        m_config[key] = value;
    }

    return true;
}

int Config::getPort() const
{
    return std::stoi(
        m_config.at("PORT"));
}

int Config::getThreadPoolSize() const
{
    return std::stoi(
        m_config.at("THREAD_POOL_SIZE"));
}

int Config::getRateLimitMaxRequests() const
{
    return std::stoi(
        m_config.at(
            "RATE_LIMIT_MAX_REQUESTS"));
}

int Config::getRateLimitWindowSeconds() const
{
    return std::stoi(
        m_config.at(
            "RATE_LIMIT_WINDOW_SECONDS"));
}

std::string Config::getAuthToken() const
{
    return m_config.at(
        "AUTH_TOKEN");
}