#include "../header/Trie.h"

// ==================== TrieNode Implementation ====================

TrieNode::TrieNode() : isEndOfWord(false), wordFrequency(0) {}

TrieNode::~TrieNode() {
    for (auto& pair : children) {
        delete pair.second;
    }
}

// ==================== Trie Implementation ====================

Trie::Trie() {
    root = new TrieNode();
}

Trie::~Trie() {
    delete root;
}

/**
 * Helper function for collecting all words with a given prefix
 * Uses DFS (Depth-First Search) to traverse the Trie
 * Time Complexity: O(n) where n is nodes in subtree
 */
void Trie::collectWords(TrieNode* node, string& currentWord, vector<string>& results, int limit) {
    if (results.size() >= limit) return;
    
    if (node->isEndOfWord) {
        results.push_back(currentWord);
    }
    
    // DFS traversal through all children
    for (auto& pair : node->children) {
        currentWord.push_back(pair.first);
        collectWords(pair.second, currentWord, results, limit);
        currentWord.pop_back();  // Backtrack
    }
}

/**
 * Helper function to collect file IDs from a subtree
 * Uses DFS to find all files containing words with given prefix
 */
void Trie::collectFileIds(TrieNode* node, set<int>& allFileIds) {
    if (node->isEndOfWord) {
        allFileIds.insert(node->fileIds.begin(), node->fileIds.end());
    }
    
    for (auto& pair : node->children) {
        collectFileIds(pair.second, allFileIds);
    }
}

/**
 * Insert a word into the Trie with associated file ID
 * 
 * Algorithm:
 * 1. Start from root
 * 2. For each character, create child node if doesn't exist
 * 3. Move to child node
 * 4. Mark last node as end of word and add file ID
 * 
 * Time Complexity: O(m) where m is word length
 */
void Trie::insert(const string& word, int fileId) {
    TrieNode* current = root;
    
    for (char c : word) {
        if (current->children.find(c) == current->children.end()) {
            current->children[c] = new TrieNode();
        }
        current = current->children[c];
    }
    
    current->isEndOfWord = true;
    current->fileIds.insert(fileId);
    current->wordFrequency++;
}

/**
 * Search for exact word match
 * 
 * Algorithm:
 * 1. Traverse Trie character by character
 * 2. If any character not found, word doesn't exist
 * 3. If all characters found and isEndOfWord is true, word exists
 * 
 * Time Complexity: O(m) where m is word length
 */
vector<int> Trie::search(const string& word) {
    TrieNode* current = root;
    
    for (char c : word) {
        if (current->children.find(c) == current->children.end()) {
            return {};
        }
        current = current->children[c];
    }
    
    if (current->isEndOfWord) {
        return vector<int>(current->fileIds.begin(), current->fileIds.end());
    }
    return {};
}

/**
 * Check if any word starts with the given prefix
 * Time Complexity: O(m) where m is prefix length
 */
bool Trie::startsWith(const string& prefix) {
    TrieNode* current = root;
    
    for (char c : prefix) {
        if (current->children.find(c) == current->children.end()) {
            return false;
        }
        current = current->children[c];
    }
    return true;
}

/**
 * Get all files containing words that start with given prefix
 * Time Complexity: O(m + n) where n is nodes in subtree
 */
vector<int> Trie::searchByPrefix(const string& prefix) {
    TrieNode* current = root;
    
    for (char c : prefix) {
        if (current->children.find(c) == current->children.end()) {
            return {};
        }
        current = current->children[c];
    }
    
    set<int> allFileIds;
    collectFileIds(current, allFileIds);
    
    return vector<int>(allFileIds.begin(), allFileIds.end());
}

/**
 * Autocomplete - Get words starting with prefix
 * Time Complexity: O(m + k) where k is number of matching words
 */
vector<string> Trie::autocomplete(const string& prefix, int limit) {
    vector<string> results;
    TrieNode* current = root;
    
    for (char c : prefix) {
        if (current->children.find(c) == current->children.end()) {
            return results;
        }
        current = current->children[c];
    }
    
    string currentWord = prefix;
    collectWords(current, currentWord, results, limit);
    
    return results;
}

/**
 * Get word frequency
 */
int Trie::getWordFrequency(const string& word) {
    TrieNode* current = root;
    
    for (char c : word) {
        if (current->children.find(c) == current->children.end()) {
            return 0;
        }
        current = current->children[c];
    }
    
    return current->isEndOfWord ? current->wordFrequency : 0;
}

/**
 * Clear all data from the Trie
 * Deletes old root and creates new empty root
 */
void Trie::clear() {
    delete root;
    root = new TrieNode();
}
