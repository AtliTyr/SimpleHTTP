#pragma once
#include <string>
#include <unordered_map>

class Request {
private:
    std::string method;
    std::string path;
    std::string version;
    std::unordered_map<std::string, std::string> headers;
    std::string body;

public:
    Request() = default;
    
    void setMethod(const std::string& m) { method = m; }
    void setPath(const std::string& p) { path = p; }
    void setVersion(const std::string& v) { version = v; }
    void setBody(const std::string& b) { body = b; }
    void addHeader(const std::string& key, const std::string& value) { headers[key] = value; }
    
    const std::string& getMethod() const { return method; }
    const std::string& getPath() const { return path; }
    const std::string& getVersion() const { return version; }
    const std::string& getBody() const { return body; }
    std::string getHeader(const std::string& key) const;
    bool hasHeader(const std::string& key) const;
    
    void parse(const std::string& rawRequest);
};