#ifndef WORD_GRAPH_H
#define WORD_GRAPH_H

#include <string>
#include <vector>
#include <unordered_map>
#include <unordered_set>
#include <set>
#include <queue>
#include <algorithm>

using namespace std;

/**
 * WordGraph - Graph data structure for word associations
 * 
 * DSA Concepts:
 * 1. Adjacency List representation - O(V + E) space
 * 2. BFS (Breadth-First Search) - for finding related words
 * 3. DFS (Depth-First Search) - for traversing connections
 * 4. Weighted edges - frequency of co-occurrence
 * 
 * Use Cases:
 * - Find words that frequently appear together
 * - Suggest related search terms
 * - Find similar documents
 * 
 * Time Complexities:
 * - Add edge: O(1) average
 * - BFS/DFS: O(V + E)
 * - Find related words: O(V + E)
 */

// Edge represents connection between two words
struct WordEdge {
    string targetWord;
    int weight;  // How many times words appear together
    
    WordEdge(const string& target, int w = 1) : targetWord(target), weight(w) {}
};

class WordGraph {
private:
    // Adjacency list: word -> list of connected words with weights
    unordered_map<string, vector<WordEdge>> adjacencyList;
    
    // Document-word mapping for document similarity
    unordered_map<int, set<string>> documentWords;  // fileId -> words in that file
    
    int totalEdges;

public:
    WordGraph();
    
    // Graph construction
    void addEdge(const string& word1, const string& word2);
    void addDocumentWords(int fileId, const vector<string>& words);
    void removeDocument(int fileId);
    void clear();
    
    // BFS - Find related words within N hops
    vector<pair<string, int>> findRelatedWordsBFS(const string& word, int maxDepth = 2);
    
    // DFS - Find all connected words
    vector<string> findConnectedWordsDFS(const string& word, int maxWords = 20);
    
    // Document similarity using Jaccard coefficient
    vector<pair<int, double>> findSimilarDocuments(int fileId, int topK = 5);
    
    // Get most connected words (hub words)
    vector<pair<string, int>> getMostConnectedWords(int topK = 10);
    
    // Get edge weight between two words
    int getEdgeWeight(const string& word1, const string& word2);
    
    // Statistics
    int getNodeCount() const;
    int getEdgeCount() const;
    vector<string> getNeighbors(const string& word);
};

#endif // WORD_GRAPH_H
