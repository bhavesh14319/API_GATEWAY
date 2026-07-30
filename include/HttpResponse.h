#pragma once
#include <string>
#include <unordered_map>

class HttpResponse{
    public:
        HttpResponse();
        void setStatusCode(int statusCode);
        int getStatusCode();
        void setBody(const std::string& body);

        void addHeader(const std::string & key, const std::string & value);
        std::string serialize() const;

    private:
        int m_statusCode;
        std::string m_body;

        std::unordered_map<std::string, std::string> m_headers;

        std::string getStatusText() const;

};