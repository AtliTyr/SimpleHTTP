#include "Router.h"
#include <iostream>

Router::Router() {
    notFoundHandler = [](const Request& req) -> Response {
        return Response::notFound("<h1>404 Not Found</h1><p>The requested resource was not found.</p>");
    };
}

void Router::addRoute(const std::string& path, Handler handler) {
    routes[path] = handler;
    std::cout << "Route registered: " << path << std::endl;
}

Response Router::route(const Request& request) const {
    auto it = routes.find(request.getPath());
    if (it != routes.end()) {
        return it->second(request);
    }
    return notFoundHandler(request);
}

bool Router::hasRoute(const std::string& path) const {
    return routes.find(path) != routes.end();
}

void Router::setNotFoundHandler(Handler handler) {
    notFoundHandler = handler;
}