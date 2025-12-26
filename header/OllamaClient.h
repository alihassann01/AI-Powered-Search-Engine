#ifndef OLLAMA_CLIENT_H
#define OLLAMA_CLIENT_H

#include <string>
#include <vector>

#ifdef _WIN32
    #define WIN32_LEAN_AND_MEAN
    #include <winsock2.h>
    #include <ws2tcpip.h>
    #pragma comment(lib, "ws2_32.lib")
#else
    #include <sys/socket.h>
    #include <netinet/in.h>
    #include <arpa/inet.h>
    #include <unistd.h>
    #include <netdb.h>
#endif

using namespace std;

/**
 * OllamaClient - HTTP client for Ollama REST API
 * 
 * Communicates with Ollama server running locally to generate
 * AI-powered summaries using Lfm2-1.2B model.
 * 
 * Uses WinSock2 on Windows, standard sockets on Unix.
 * No external dependencies required.
 */
class OllamaClient {
private:
    string host;
    int port;
    string model;
    bool wsaInitialized;
    
    // Send HTTP POST request and get response
    string sendPostRequest(const string& endpoint, const string& jsonBody);
    
    // Send HTTP GET request and get response
    string sendGetRequest(const string& endpoint);
    
    // Parse JSON response to extract generated text
    string parseGeneratedText(const string& response);
    
    // Escape special characters for JSON
    string escapeJson(const string& text);

public:
    /**
     * Constructor
     * @param host Ollama server host (default: localhost)
     * @param port Ollama server port (default: 11434)
     * @param model Model to use (default: Lfm2-1.2B)
     */
    OllamaClient(const string& host = "localhost", int port = 11434, const string& model = "sam860/LFM2:1.2b");
    
    /**
     * Destructor - cleanup WinSock
     */
    ~OllamaClient();
    
    /**
     * Check if Ollama server is running and accessible
     * @return true if server responds, false otherwise
     */
    bool isServerRunning();
    
    /**
     * Generate a summary of content based on a search query
     * @param query The user's search query
     * @param context The matched content from search results
     * @return AI-generated summary (2-3 lines)
     */
    string generateSummary(const string& query, const string& context);
    
    /**
     * Set the model to use
     * @param modelName Name of the model (e.g., "tinyllama", "llama2")
     */
    void setModel(const string& modelName);
    
    /**
     * Get current model name
     */
    string getModel() const;
};

#endif // OLLAMA_CLIENT_H
