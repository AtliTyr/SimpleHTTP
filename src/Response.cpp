#include "Response.h"
#include <sstream>

void Response::setStatus(int code, const std::string& message) {
    statusCode = code;
    if (!message.empty()) {
        statusMessage = message;
    } else {
        switch (code) {
            case 200: statusMessage = "OK"; break;
            case 400: statusMessage = "Bad Request"; break;
            case 404: statusMessage = "Not Found"; break;
            case 500: statusMessage = "Internal Server Error"; break;
            default: statusMessage = "Unknown";
        }
    }
}

void Response::setHeader(const std::string& key, const std::string& value) {
    headers[key] = value;
}

void Response::setContentType(const std::string& type) {
    setHeader("Content-Type", type);
}

std::string Response::toString() const {
    std::ostringstream response;
    response << "HTTP/1.1 " << statusCode << " " << statusMessage << "\r\n";
    
    // Add Content-Length if body present
    std::string responseBody = body;
    response << "Content-Length: " << responseBody.length() << "\r\n";
    
    // Add other headers
    for (const auto& header : headers) {
        response << header.first << ": " << header.second << "\r\n";
    }
    
    response << "Connection: close\r\n";
    response << "\r\n";
    response << responseBody;
    
    return response.str();
}

Response Response::ok(const std::string& body, const std::string& contentType) {
    Response resp;
    resp.setStatus(200);
    resp.setContentType(contentType);
    resp.setBody(body);
    return resp;
}

Response Response::notFound(const std::string& body) {
    Response resp;
    resp.setStatus(404);
    resp.setContentType("text/html");
    resp.setBody(body.empty() ? "<h1>404 Not Found</h1>" : body);
    return resp;
}

Response Response::internalError(const std::string& body) {
    Response resp;
    resp.setStatus(500);
    resp.setContentType("text/html");
    resp.setBody(body.empty() ? "<h1>500 Internal Server Error</h1>" : body);
    return resp;
}

Response Response::badRequest(const std::string& body) {
    Response resp;
    resp.setStatus(400);
    resp.setContentType("text/html");
    resp.setBody(body.empty() ? "<h1>400 Bad Request</h1>" : body);
    return resp;
}