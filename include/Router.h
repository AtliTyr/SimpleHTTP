#pragma once
#include <functional>
#include <unordered_map>
#include <memory>
#include "Request.h"
#include "Response.h"

using Handler = std::function<Response(const Request&)>;

class Router {
private:
    std::unordered_map<std::string, Handler> routes;
    Handler notFoundHandler;
    
public:
    Router();
    
    void addRoute(const std::string& path, Handler handler);
    void setNotFoundHandler(Handler handler);
    
    Response route(const Request& request) const;
    bool hasRoute(const std::string& path) const;
};