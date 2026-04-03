#include "Request.h"
#include <sstream>
#include <iostream>
#include <algorithm>

std::string Request::getHeader(const std::string& key) const {
    auto it = headers.find(key);
    if (it != headers.end()) {
        return it->second;
    }
    return "";
}

bool Request::hasHeader(const std::string& key) const {
    return headers.find(key) != headers.end();
}

void Request::parse(const std::string& rawRequest) {
    std::istringstream stream(rawRequest);
    std::string line;
    
    // Парсим первую строку (Request Line)
    if (std::getline(stream, line) && !line.empty()) {
        // Удаляем \r в конце строки
        if (line.back() == '\r') {
            line.pop_back();
        }
        
        std::istringstream requestLine(line);
        requestLine >> method >> path >> version;
    }
    
    // Парсим заголовки
    while (std::getline(stream, line) && line != "\r" && !line.empty()) {
        if (line.back() == '\r') {
            line.pop_back();
        }
        
        size_t colonPos = line.find(':');
        if (colonPos != std::string::npos) {
            std::string key = line.substr(0, colonPos);
            std::string value = line.substr(colonPos + 1);
            
            // Удаляем пробелы в начале значения
            size_t start = value.find_first_not_of(" \t");
            if (start != std::string::npos) {
                value = value.substr(start);
            }
            
            // Удаляем пробелы в конце значения
            size_t end = value.find_last_not_of(" \t");
            if (end != std::string::npos) {
                value = value.substr(0, end + 1);
            }
            
            headers[key] = value;
        }
    }
    
    // Парсим тело запроса
    std::string remaining;
    while (std::getline(stream, line)) {
        if (!remaining.empty()) remaining += "\n";
        remaining += line;
    }
    
    // Проверяем Content-Length для тела
    if (hasHeader("Content-Length")) {
        int contentLength = std::stoi(getHeader("Content-Length"));
        if (contentLength > 0 && remaining.length() >= contentLength) {
            body = remaining.substr(0, contentLength);
        }
    } else {
        body = remaining;
    }
}