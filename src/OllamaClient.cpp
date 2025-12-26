#include "../header/OllamaClient.h"
#include <sstream>
#include <iostream>
#include <cstring>

// ==================== Constructor/Destructor ====================

OllamaClient::OllamaClient(const string& host, int port, const string& model) 
    : host(host), port(port), model(model), wsaInitialized(false) {
#ifdef _WIN32
    WSADATA wsaData;
    if (WSAStartup(MAKEWORD(2, 2), &wsaData) == 0) {
        wsaInitialized = true;
    }
#endif
}

OllamaClient::~OllamaClient() {
#ifdef _WIN32
    if (wsaInitialized) {
        WSACleanup();
    }
#endif
}

// ==================== Private Methods ====================

string OllamaClient::escapeJson(const string& text) {
    string result;
    result.reserve(text.size() * 2);
    
    for (char c : text) {
        switch (c) {
            case '"':  result += "\\\""; break;
            case '\\': result += "\\\\"; break;
            case '\n': result += "\\n"; break;
            case '\r': result += "\\r"; break;
            case '\t': result += "\\t"; break;
            default:
                if (c >= 0 && c < 32) {
                    // Skip other control characters
                } else {
                    result += c;
                }
        }
    }
    return result;
}

string OllamaClient::sendPostRequest(const string& endpoint, const string& jsonBody) {
    string response;
    
#ifdef _WIN32
    if (!wsaInitialized) {
        return "Error: WinSock not initialized";
    }
    
    // Create socket
    SOCKET sock = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (sock == INVALID_SOCKET) {
        return "Error: Failed to create socket";
    }
    
    // Set timeout (10 seconds for AI generation)
    DWORD timeout = 60000; // 60 seconds
    setsockopt(sock, SOL_SOCKET, SO_RCVTIMEO, (const char*)&timeout, sizeof(timeout));
    setsockopt(sock, SOL_SOCKET, SO_SNDTIMEO, (const char*)&timeout, sizeof(timeout));
    
    // Resolve hostname
    struct addrinfo hints, *result;
    memset(&hints, 0, sizeof(hints));
    hints.ai_family = AF_INET;
    hints.ai_socktype = SOCK_STREAM;
    
    if (getaddrinfo(host.c_str(), to_string(port).c_str(), &hints, &result) != 0) {
        closesocket(sock);
        return "Error: Failed to resolve hostname";
    }
    
    // Connect
    if (connect(sock, result->ai_addr, (int)result->ai_addrlen) == SOCKET_ERROR) {
        freeaddrinfo(result);
        closesocket(sock);
        return "Error: Failed to connect to Ollama server. Is it running?";
    }
    freeaddrinfo(result);
    
    // Build HTTP request
    stringstream request;
    request << "POST " << endpoint << " HTTP/1.1\r\n";
    request << "Host: " << host << ":" << port << "\r\n";
    request << "Content-Type: application/json\r\n";
    request << "Content-Length: " << jsonBody.length() << "\r\n";
    request << "Connection: close\r\n";
    request << "\r\n";
    request << jsonBody;
    
    string requestStr = request.str();
    
    // Send request
    if (send(sock, requestStr.c_str(), (int)requestStr.length(), 0) == SOCKET_ERROR) {
        closesocket(sock);
        return "Error: Failed to send request";
    }
    
    // Receive response
    char buffer[4096];
    int bytesReceived;
    
    while ((bytesReceived = recv(sock, buffer, sizeof(buffer) - 1, 0)) > 0) {
        buffer[bytesReceived] = '\0';
        response += buffer;
    }
    
    closesocket(sock);
    
#else
    // Unix socket implementation
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        return "Error: Failed to create socket";
    }
    
    struct timeval timeout;
    timeout.tv_sec = 60;
    timeout.tv_usec = 0;
    setsockopt(sock, SOL_SOCKET, SO_RCVTIMEO, &timeout, sizeof(timeout));
    setsockopt(sock, SOL_SOCKET, SO_SNDTIMEO, &timeout, sizeof(timeout));
    
    struct hostent* server = gethostbyname(host.c_str());
    if (!server) {
        close(sock);
        return "Error: Failed to resolve hostname";
    }
    
    struct sockaddr_in serverAddr;
    memset(&serverAddr, 0, sizeof(serverAddr));
    serverAddr.sin_family = AF_INET;
    memcpy(&serverAddr.sin_addr.s_addr, server->h_addr, server->h_length);
    serverAddr.sin_port = htons(port);
    
    if (connect(sock, (struct sockaddr*)&serverAddr, sizeof(serverAddr)) < 0) {
        close(sock);
        return "Error: Failed to connect to Ollama server. Is it running?";
    }
    
    stringstream request;
    request << "POST " << endpoint << " HTTP/1.1\r\n";
    request << "Host: " << host << ":" << port << "\r\n";
    request << "Content-Type: application/json\r\n";
    request << "Content-Length: " << jsonBody.length() << "\r\n";
    request << "Connection: close\r\n";
    request << "\r\n";
    request << jsonBody;
    
    string requestStr = request.str();
    
    if (write(sock, requestStr.c_str(), requestStr.length()) < 0) {
        close(sock);
        return "Error: Failed to send request";
    }
    
    char buffer[4096];
    int bytesReceived;
    
    while ((bytesReceived = read(sock, buffer, sizeof(buffer) - 1)) > 0) {
        buffer[bytesReceived] = '\0';
        response += buffer;
    }
    
    close(sock);
#endif
    
    return response;
}

string OllamaClient::parseGeneratedText(const string& response) {
    string result;
    
    // Ollama streams responses as multiple JSON objects
    // Each contains a "response" field with partial text
    // The final object has "done": true
    
    size_t pos = 0;
    while (pos < response.length()) {
        // Find "response":" pattern
        size_t respStart = response.find("\"response\":\"", pos);
        if (respStart == string::npos) break;
        
        respStart += 12; // Move past "response":"
        
        // Find end of response value (handle escaped quotes)
        size_t respEnd = respStart;
        while (respEnd < response.length()) {
            if (response[respEnd] == '"' && (respEnd == 0 || response[respEnd-1] != '\\')) {
                break;
            }
            respEnd++;
        }
        
        string chunk = response.substr(respStart, respEnd - respStart);
        
        // Unescape the chunk
        string unescaped;
        for (size_t i = 0; i < chunk.length(); i++) {
            if (chunk[i] == '\\' && i + 1 < chunk.length()) {
                switch (chunk[i + 1]) {
                    case 'n': unescaped += '\n'; i++; break;
                    case 'r': unescaped += '\r'; i++; break;
                    case 't': unescaped += '\t'; i++; break;
                    case '"': unescaped += '"'; i++; break;
                    case '\\': unescaped += '\\'; i++; break;
                    default: unescaped += chunk[i]; break;
                }
            } else {
                unescaped += chunk[i];
            }
        }
        
        result += unescaped;
        pos = respEnd + 1;
    }
    
    return result;
}

// ==================== Public Methods ====================

bool OllamaClient::isServerRunning() {
    string response = sendGetRequest("/api/tags");
    return response.find("\"models\"") != string::npos || 
           response.find("HTTP/1.1 200") != string::npos;
}

string OllamaClient::sendGetRequest(const string& endpoint) {
    string response;
    
#ifdef _WIN32
    if (!wsaInitialized) {
        return "Error: WinSock not initialized";
    }
    
    // Create socket
    SOCKET sock = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (sock == INVALID_SOCKET) {
        return "Error: Failed to create socket";
    }
    
    // Set timeout
    DWORD timeout = 5000; // 5 seconds for status check
    setsockopt(sock, SOL_SOCKET, SO_RCVTIMEO, (const char*)&timeout, sizeof(timeout));
    setsockopt(sock, SOL_SOCKET, SO_SNDTIMEO, (const char*)&timeout, sizeof(timeout));
    
    // Resolve hostname
    struct addrinfo hints, *result;
    memset(&hints, 0, sizeof(hints));
    hints.ai_family = AF_INET;
    hints.ai_socktype = SOCK_STREAM;
    
    if (getaddrinfo(host.c_str(), to_string(port).c_str(), &hints, &result) != 0) {
        closesocket(sock);
        return "Error: Failed to resolve hostname";
    }
    
    // Connect
    if (connect(sock, result->ai_addr, (int)result->ai_addrlen) == SOCKET_ERROR) {
        freeaddrinfo(result);
        closesocket(sock);
        return "Error: Failed to connect to Ollama server. Is it running?";
    }
    freeaddrinfo(result);
    
    // Build HTTP GET request
    stringstream request;
    request << "GET " << endpoint << " HTTP/1.1\r\n";
    request << "Host: " << host << ":" << port << "\r\n";
    request << "Connection: close\r\n";
    request << "\r\n";
    
    string requestStr = request.str();
    
    // Send request
    if (send(sock, requestStr.c_str(), (int)requestStr.length(), 0) == SOCKET_ERROR) {
        closesocket(sock);
        return "Error: Failed to send request";
    }
    
    // Receive response
    char buffer[4096];
    int bytesReceived;
    
    while ((bytesReceived = recv(sock, buffer, sizeof(buffer) - 1, 0)) > 0) {
        buffer[bytesReceived] = '\0';
        response += buffer;
    }
    
    closesocket(sock);
    
#else
    // Unix socket implementation
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        return "Error: Failed to create socket";
    }
    
    struct timeval timeout;
    timeout.tv_sec = 5;
    timeout.tv_usec = 0;
    setsockopt(sock, SOL_SOCKET, SO_RCVTIMEO, &timeout, sizeof(timeout));
    setsockopt(sock, SOL_SOCKET, SO_SNDTIMEO, &timeout, sizeof(timeout));
    
    struct hostent* server = gethostbyname(host.c_str());
    if (!server) {
        close(sock);
        return "Error: Failed to resolve hostname";
    }
    
    struct sockaddr_in serverAddr;
    memset(&serverAddr, 0, sizeof(serverAddr));
    serverAddr.sin_family = AF_INET;
    memcpy(&serverAddr.sin_addr.s_addr, server->h_addr, server->h_length);
    serverAddr.sin_port = htons(port);
    
    if (connect(sock, (struct sockaddr*)&serverAddr, sizeof(serverAddr)) < 0) {
        close(sock);
        return "Error: Failed to connect to Ollama server. Is it running?";
    }
    
    stringstream request;
    request << "GET " << endpoint << " HTTP/1.1\r\n";
    request << "Host: " << host << ":" << port << "\r\n";
    request << "Connection: close\r\n";
    request << "\r\n";
    
    string requestStr = request.str();
    
    if (write(sock, requestStr.c_str(), requestStr.length()) < 0) {
        close(sock);
        return "Error: Failed to send request";
    }
    
    char buffer[4096];
    int bytesReceived;
    
    while ((bytesReceived = read(sock, buffer, sizeof(buffer) - 1)) > 0) {
        buffer[bytesReceived] = '\0';
        response += buffer;
    }
    
    close(sock);
#endif
    
    return response;
}

string OllamaClient::generateSummary(const string& query, const string& context) {
    // Truncate context if too long (TinyLlama has limited context window)
    string truncatedContext = context;
    if (truncatedContext.length() > 2000) {
        truncatedContext = truncatedContext.substr(0, 2000) + "...";
    }
    
    // Build prompt for summarization
    stringstream prompt;
    prompt << "Based on the following search results for \\\"" << escapeJson(query) << "\\\", ";
    prompt << "provide a brief 2-3 sentence summary of the key information found:\\n\\n";
    prompt << escapeJson(truncatedContext) << "\\n\\n";
    prompt << "Summary:";
    
    // Build JSON request body
    stringstream jsonBody;
    jsonBody << "{";
    jsonBody << "\"model\":\"" << model << "\",";
    jsonBody << "\"prompt\":\"" << prompt.str() << "\",";
    jsonBody << "\"stream\":false,";  // Get complete response at once
    jsonBody << "\"options\":{";
    jsonBody << "\"temperature\":0.7,";
    jsonBody << "\"num_predict\":150";  // Limit response length
    jsonBody << "}";
    jsonBody << "}";
    
    string response = sendPostRequest("/api/generate", jsonBody.str());
    
    // Check for errors
    if (response.find("Error:") == 0) {
        return response;
    }
    
    // Parse the response
    string generated = parseGeneratedText(response);
    
    if (generated.empty()) {
        // Try to extract error message
        if (response.find("error") != string::npos) {
            return "Error: Failed to generate summary. Check if Ollama is running.";
        }
        return "Error: Empty response from AI model.";
    }
    
    return generated;
}

void OllamaClient::setModel(const string& modelName) {
    model = modelName;
}

string OllamaClient::getModel() const {
    return model;
}
