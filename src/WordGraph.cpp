#include "../header/WordGraph.h"

WordGraph::WordGraph() : totalEdges(0) {}

/**
 * Add edge between two words (they appear together in a document)
 * If edge exists, increment weight
 * 
 * Time Complexity: O(degree of word1)
 */
void WordGraph::addEdge(const string& word1, const string& word2) {
    if (word1 == word2) return;  // No self-loops
    
    // Check if edge already exists for word1 -> word2
    bool found = false;
    for (WordEdge& edge : adjacencyList[word1]) {
        if (edge.targetWord == word2) {
            edge.weight++;
            found = true;
            break;
        }
    }
    if (!found) {
        adjacencyList[word1].push_back(WordEdge(word2, 1));
        totalEdges++;
    }
    
    // Add reverse edge (undirected graph)
    found = false;
    for (WordEdge& edge : adjacencyList[word2]) {
        if (edge.targetWord == word1) {
            edge.weight++;
            found = true;
            break;
        }
    }
    if (!found) {
        adjacencyList[word2].push_back(WordEdge(word1, 1));
    }
}

/**
 * Add words from a document and create edges between adjacent words
 * 
 * Time Complexity: O(n) where n is number of words
 */
void WordGraph::addDocumentWords(int fileId, const vector<string>& words) {
    // Store words for this document
    for (const string& word : words) {
        documentWords[fileId].insert(word);
    }
    
    // Create edges between adjacent words (window size = 3)
    int windowSize = 3;
    for (int i = 0; i < words.size(); i++) {
        for (int j = i + 1; j < min((int)words.size(), i + windowSize); j++) {
            addEdge(words[i], words[j]);
        }
    }
}

/**
 * Remove a document's contribution to the graph
 */
void WordGraph::removeDocument(int fileId) {
    documentWords.erase(fileId);
    // Note: We don't remove edges as it's expensive
    // Edges will become stale but still useful for suggestions
}

/**
 * Clear all graph data
 */
void WordGraph::clear() {
    adjacencyList.clear();
    documentWords.clear();
    totalEdges = 0;
}

/**
 * BFS (Breadth-First Search) - Find related words within N hops
 * 
 * Algorithm:
 * 1. Start from source word
 * 2. Explore all neighbors at distance 1
 * 3. Then distance 2, and so on up to maxDepth
 * 4. Return words with their distances
 * 
 * Time Complexity: O(V + E)
 * Space Complexity: O(V) for visited set
 */
vector<pair<string, int>> WordGraph::findRelatedWordsBFS(const string& word, int maxDepth) {
    vector<pair<string, int>> related;
    
    if (adjacencyList.find(word) == adjacencyList.end()) {
        return related;
    }
    
    unordered_set<string> visited;
    queue<pair<string, int>> bfsQueue;  // (word, depth)
    
    bfsQueue.push({word, 0});
    visited.insert(word);
    
    while (!bfsQueue.empty()) {
        string current = bfsQueue.front().first;
        int depth = bfsQueue.front().second;
        bfsQueue.pop();
        
        if (depth > 0) {  // Don't include source word
            related.push_back({current, depth});
        }
        
        if (depth >= maxDepth) continue;
        
        // Explore neighbors
        for (const WordEdge& edge : adjacencyList[current]) {
            if (visited.find(edge.targetWord) == visited.end()) {
                visited.insert(edge.targetWord);
                bfsQueue.push({edge.targetWord, depth + 1});
            }
        }
    }
    
    // Sort by depth (closer words first)
    sort(related.begin(), related.end(), 
         [](const pair<string, int>& a, const pair<string, int>& b) {
             return a.second < b.second;
         });
    
    return related;
}

/**
 * DFS (Depth-First Search) - Find all connected words
 * Uses iterative DFS with stack
 * 
 * Time Complexity: O(V + E)
 */
vector<string> WordGraph::findConnectedWordsDFS(const string& word, int maxWords) {
    vector<string> connected;
    
    if (adjacencyList.find(word) == adjacencyList.end()) {
        return connected;
    }
    
    unordered_set<string> visited;
    vector<string> dfsStack;  // Using vector as stack
    
    dfsStack.push_back(word);
    
    while (!dfsStack.empty() && connected.size() < maxWords) {
        string current = dfsStack.back();
        dfsStack.pop_back();
        
        if (visited.find(current) != visited.end()) continue;
        visited.insert(current);
        
        if (current != word) {
            connected.push_back(current);
        }
        
        // Add neighbors to stack (sorted by weight for better results)
        vector<WordEdge> neighbors = adjacencyList[current];
        sort(neighbors.begin(), neighbors.end(),
             [](const WordEdge& a, const WordEdge& b) {
                 return a.weight > b.weight;
             });
        
        for (const WordEdge& edge : neighbors) {
            if (visited.find(edge.targetWord) == visited.end()) {
                dfsStack.push_back(edge.targetWord);
            }
        }
    }
    
    return connected;
}

/**
 * Find similar documents using Jaccard Similarity coefficient
 * 
 * Jaccard(A, B) = |A ∩ B| / |A ∪ B|
 * 
 * Higher score = more similar documents
 * 
 * Time Complexity: O(D * W) where D is documents, W is avg words per doc
 */
vector<pair<int, double>> WordGraph::findSimilarDocuments(int fileId, int topK) {
    vector<pair<int, double>> similarities;
    
    if (documentWords.find(fileId) == documentWords.end()) {
        return similarities;
    }
    
    const set<string>& sourceWords = documentWords[fileId];
    
    for (const auto& pair : documentWords) {
        if (pair.first == fileId) continue;  // Skip self
        
        const set<string>& targetWords = pair.second;
        
        // Calculate intersection
        int intersection = 0;
        for (const string& word : sourceWords) {
            if (targetWords.count(word)) {
                intersection++;
            }
        }
        
        // Calculate union
        int unionSize = sourceWords.size() + targetWords.size() - intersection;
        
        // Jaccard coefficient
        double jaccard = (unionSize > 0) ? (double)intersection / unionSize : 0.0;
        
        if (jaccard > 0) {
            similarities.push_back({pair.first, jaccard});
        }
    }
    
    // Sort by similarity (highest first)
    sort(similarities.begin(), similarities.end(),
         [](const pair<int, double>& a, const pair<int, double>& b) {
             return a.second > b.second;
         });
    
    // Return top K
    if (similarities.size() > topK) {
        similarities.resize(topK);
    }
    
    return similarities;
}

/**
 * Get most connected words (hub words)
 * These are common words that connect many other words
 * 
 * Time Complexity: O(V log V) for sorting
 */
vector<pair<string, int>> WordGraph::getMostConnectedWords(int topK) {
    vector<pair<string, int>> hubWords;
    
    for (const auto& pair : adjacencyList) {
        int totalWeight = 0;
        for (const WordEdge& edge : pair.second) {
            totalWeight += edge.weight;
        }
        hubWords.push_back({pair.first, totalWeight});
    }
    
    // Sort by connection count
    sort(hubWords.begin(), hubWords.end(),
         [](const pair<string, int>& a, const pair<string, int>& b) {
             return a.second > b.second;
         });
    
    if (hubWords.size() > topK) {
        hubWords.resize(topK);
    }
    
    return hubWords;
}

/**
 * Get edge weight between two words
 */
int WordGraph::getEdgeWeight(const string& word1, const string& word2) {
    if (adjacencyList.find(word1) == adjacencyList.end()) {
        return 0;
    }
    
    for (const WordEdge& edge : adjacencyList[word1]) {
        if (edge.targetWord == word2) {
            return edge.weight;
        }
    }
    
    return 0;
}

/**
 * Get number of unique words (nodes) in the graph
 */
int WordGraph::getNodeCount() const {
    return adjacencyList.size();
}

/**
 * Get number of edges in the graph
 */
int WordGraph::getEdgeCount() const {
    return totalEdges;
}

/**
 * Get all neighbors of a word
 */
vector<string> WordGraph::getNeighbors(const string& word) {
    vector<string> neighbors;
    
    if (adjacencyList.find(word) != adjacencyList.end()) {
        for (const WordEdge& edge : adjacencyList[word]) {
            neighbors.push_back(edge.targetWord);
        }
    }
    
    return neighbors;
}
