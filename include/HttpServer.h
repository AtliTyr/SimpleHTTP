#pragma once
#include <winsock2.h>
#include <ws2tcpip.h>
#include <string>
#include <memory>
#include <atomic>
#include "Router.h"
#include "ThreadPool.h"
#include "Request.h"
#include "Response.h"

#pragma comment(lib, "ws2_32.lib")

class HttpServer {
private:
    std::string ip;
    int port;
    SOCKET listenSocket;
    std::unique_ptr<Router> router;
    std::unique_ptr<ThreadPool> threadPool;
    std::atomic<bool> running;
    
    bool initializeWinsock();
    bool createSocket();
    bool bindSocket();
    bool startListening();
    void acceptConnections();
    void handleClient(SOCKET clientSocket);
    Request parseRequest(const std::string& rawRequest);
    void sendResponse(SOCKET clientSocket, const Response& response);
    
public:
    HttpServer(const std::string& ip = "0.0.0.0", int port = 8080, size_t threadCount = 4);
    ~HttpServer();
    
    void run();
    void stop();
    
    Router& getRouter() { return *router; }
    void addRoute(const std::string& path, Handler handler);
};