#include "HttpResponse.h"

HttpResponse::HttpResponse()
    : m_statusCode(200)
{
   

    m_headers["Connection"] = "close";
}


void HttpResponse::setStatusCode(
    int statusCode)
{
    m_statusCode = statusCode;
}

int HttpResponse::getStatusCode(){
    return m_statusCode;
}

void HttpResponse::setBody(
    const std::string& body)
{
    m_body = body;
}

void HttpResponse::addHeader(
    const std::string& key,
    const std::string& value)
{
    m_headers[key] = value;
}


std::string HttpResponse::getStatusText() const
{
    switch (m_statusCode)
    {
        case 200:
            return "OK";

        case 404:
            return "Not Found";

        case 500:
            return "Internal Server Error";

        default:
            return "Unknown";
    }
}

std::string HttpResponse::serialize() const
{
    std::string response;

    response += "HTTP/1.1 ";

    response += std::to_string(m_statusCode);

    response += " ";

    response += getStatusText();

    response += "\r\n";

    for (const auto& header : m_headers)
    {
        response += header.first;

        response += ": ";

        response += header.second;

        response += "\r\n";
    }

    response += "Content-Length: ";

    response += std::to_string(m_body.size());

    response += "\r\n\r\n";

    response += m_body;

    return response;
}
