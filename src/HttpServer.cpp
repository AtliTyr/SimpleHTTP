#include "HttpServer.h"
#include <iostream>
#include <sstream>
#include <thread>

HttpServer::HttpServer(const std::string& ip, int port, size_t threadCount)
    : ip(ip), port(port), listenSocket(INVALID_SOCKET), running(false) {
    router = std::make_unique<Router>();
    threadPool = std::make_unique<ThreadPool>(threadCount);
}

HttpServer::~HttpServer() {
    stop();
    if (listenSocket != INVALID_SOCKET) {
        closesocket(listenSocket);
    }
    WSACleanup();
}

bool HttpServer::initializeWinsock() {
    WSADATA wsaData;
    int result = WSAStartup(MAKEWORD(2, 2), &wsaData);
    if (result != 0) {
        std::cerr << "WSAStartup failed: " << result << std::endl;
        return false;
    }
    return true;
}

bool HttpServer::createSocket() {
    listenSocket = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (listenSocket == INVALID_SOCKET) {
        std::cerr << "Socket creation failed: " << WSAGetLastError() << std::endl;
        return false;
    }
    return true;
}

bool HttpServer::bindSocket() {
    sockaddr_in serverAddr;
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(port);
    serverAddr.sin_addr.s_addr = (ip == "0.0.0.0") ? INADDR_ANY : inet_addr(ip.c_str());
    
    if (bind(listenSocket, (sockaddr*)&serverAddr, sizeof(serverAddr)) == SOCKET_ERROR) {
        std::cerr << "Bind failed: " << WSAGetLastError() << std::endl;
        return false;
    }
    return true;
}

bool HttpServer::startListening() {
    if (listen(listenSocket, SOMAXCONN) == SOCKET_ERROR) {
        std::cerr << "Listen failed: " << WSAGetLastError() << std::endl;
        return false;
    }
    return true;
}

void HttpServer::sendResponse(SOCKET clientSocket, const Response& response) {
    std::string responseStr = response.toString();
    send(clientSocket, responseStr.c_str(), responseStr.length(), 0);
}

Request HttpServer::parseRequest(const std::string& rawRequest) {
    Request request;
    std::istringstream stream(rawRequest);
    std::string line;
    
    // Parse request line
    if (std::getline(stream, line) && !line.empty() && line.back() == '\r') {
        line.pop_back(); // Remove \r
        std::istringstream requestLine(line);
        std::string method, path, version;
        requestLine >> method >> path >> version;
        
        request.setMethod(method);
        request.setPath(path);
        request.setVersion(version);
    }
    
    // Parse headers
    while (std::getline(stream, line) && line != "\r" && !line.empty()) {
        if (line.back() == '\r') line.pop_back();
        
        size_t colonPos = line.find(':');
        if (colonPos != std::string::npos) {
            std::string key = line.substr(0, colonPos);
            std::string value = line.substr(colonPos + 1);
            
            // Trim leading spaces
            size_t start = value.find_first_not_of(" \t");
            if (start != std::string::npos) {
                value = value.substr(start);
            }
            
            request.addHeader(key, value);
        }
    }
    
    // Parse body
    std::string body;
    while (std::getline(stream, line)) {
        if (!body.empty()) body += "\n";
        body += line;
    }
    request.setBody(body);
    
    return request;
}

void HttpServer::handleClient(SOCKET clientSocket) {
    char buffer[4096];
    int bytesReceived = recv(clientSocket, buffer, sizeof(buffer) - 1, 0);
    
    if (bytesReceived > 0) {
        buffer[bytesReceived] = '\0';
        
        Request request = parseRequest(buffer);
        Response response = router->route(request);
        
        sendResponse(clientSocket, response);
    }
    
    closesocket(clientSocket);
}

void HttpServer::acceptConnections() {
    while (running) {
        SOCKET clientSocket = accept(listenSocket, nullptr, nullptr);
        if (clientSocket == INVALID_SOCKET) {
            if (running) {
                std::cerr << "Accept failed: " << WSAGetLastError() << std::endl;
            }
            continue;
        }
        
        // Enqueue client handling to thread pool
        threadPool->enqueue([this, clientSocket]() {
            handleClient(clientSocket);
        });
    }
}

void HttpServer::run() {
    if (!initializeWinsock()) return;
    if (!createSocket()) return;
    if (!bindSocket()) return;
    if (!startListening()) return;
    
    running = true;
    std::cout << "HTTP Server listening on " << ip << ":" << port << std::endl;
    std::cout << "Thread pool size: " << threadPool->getTaskCount() << std::endl;
    
    acceptConnections();
}

void HttpServer::stop() {
    running = false;
    if (listenSocket != INVALID_SOCKET) {
        closesocket(listenSocket);
    }
}

void HttpServer::addRoute(const std::string& path, Handler handler) {
    router->addRoute(path, handler);
}