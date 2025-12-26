#ifndef SEARCH_ENGINE_H
#define SEARCH_ENGINE_H

#include <string>
#include <vector>
#include <set>
#include <algorithm>
#include "FileManager.h"
#include "Trie.h"
#include "InvertedIndex.h"
#include "StringMatcher.h"
#include "Ranker.h"
#include "Utils.h"
#include "WordGraph.h"
#include "OllamaClient.h"

using namespace std;

/**
 * SearchEngine - Core search engine combining all DSA components
 * 
 * Components:
 * 1. FileManager - File storage and retrieval
 * 2. Trie - Prefix-based word search
 * 3. InvertedIndex - Word to file mapping
 * 4. StringMatcher - Exact phrase matching (KMP/Rabin-Karp/Boyer-Moore)
 * 5. Ranker - TF-IDF based relevance scoring
 * 6. WordGraph - Graph for word associations (BFS/DFS)
 * 
 * Search Flow:
 * 1. Parse query into words and stems
 * 2. Use smart matching (stemming, substring)
 * 3. Use graph to find related words
 * 4. Calculate TF-IDF scores
 * 5. Rank results using Max Heap
 */
class SearchEngine {
private:
    FileManager fileManager;
    Trie trie;
    InvertedIndex invertedIndex;
    StringMatcher stringMatcher;
    Ranker ranker;
    WordGraph wordGraph;
    
    set<int> selectedFiles;
    bool searchAllFiles;

    void indexFile(int fileId);
    void unindexFile(int fileId);
    vector<int> getSearchableFiles();

public:
    SearchEngine();

    // File Management
    int addFile(const string& filePath);
    vector<int> addFiles(const vector<string>& filePaths);
    bool removeFile(int fileId);
    int getFileCount();
    int getMaxFiles();
    int getGraphNodeCount();
    int getGraphEdgeCount();
    vector<FileInfo> getAllFiles();

    // File Selection
    void selectFile(int fileId);
    void deselectFile(int fileId);
    void selectAllFiles();
    void clearSelection();
    set<int> getSelectedFiles();
    int getSelectedCount();

    // Search Functions
    vector<SearchResult> search(const string& query);
    vector<string> autocomplete(const string& prefix);
    vector<SearchResult> searchExactPhrase(const string& phrase);
    void printStats();
    
    // Graph-based Features (NEW!)
    vector<string> findRelatedWords(const string& word, int maxResults = 10);
    vector<pair<int, double>> findSimilarDocuments(int fileId, int topK = 5);
    
    // AI Analysis (uses Ollama TinyLlama)
    string analyzeWithAI(const string& query, const vector<SearchResult>& results);
    bool isAIAvailable();
    
    // Reset
    void clear();
};

#endif // SEARCH_ENGINE_H
