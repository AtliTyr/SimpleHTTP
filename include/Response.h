#pragma once
#include <string>
#include <unordered_map>

class Response {
private:
    int statusCode;
    std::string statusMessage;
    std::unordered_map<std::string, std::string> headers;
    std::string body;
    
public:
    Response() : statusCode(200), statusMessage("OK") {}
    
    void setStatus(int code, const std::string& message = "");
    void setHeader(const std::string& key, const std::string& value);
    void setBody(const std::string& b) { body = b; }
    void setContentType(const std::string& type);
    
    std::string toString() const;
    
    // Статус коды
    static Response ok(const std::string& body = "", const std::string& contentType = "text/html");
    static Response notFound(const std::string& body = "");
    static Response internalError(const std::string& body = "");
    static Response badRequest(const std::string& body = "");
};