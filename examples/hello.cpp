#include "HttpServer.h"
#include <iostream>

int main(int argc, char* argv[]) {
    // Create server on all interfaces, port 8080 with 4 threads
    HttpServer server("0.0.0.0", 8080, 4);
    
    // Add route
    server.addRoute("/api/hello", [](const Request& req) -> Response {
        return Response::ok(
            "{\"message\": \"Hello, World!\", \"status\": \"success\"}",
            "application/json"
        );
    });

    
    // Run server
    server.run();
    
    return 0;
}