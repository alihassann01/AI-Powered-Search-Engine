#ifndef TRIE_H
#define TRIE_H

#include <string>
#include <vector>
#include <unordered_map>
#include <set>

using namespace std;

/**
 * TrieNode - Each node in the Trie data structure
 * 
 * DSA Concept: Trie (Prefix Tree)
 * - Each node represents a character
 * - Children are stored in a hash map for O(1) child access
 * - fileIds stores which files contain the word ending at this node
 */
class TrieNode {
public:
    unordered_map<char, TrieNode*> children;  // Hash map for O(1) child lookup
    bool isEndOfWord;                          // Marks end of a complete word
    set<int> fileIds;                          // Files containing this word
    int wordFrequency;                         // How many times this word appears

    TrieNode();
    ~TrieNode();
};

/**
 * Trie - Prefix Tree for efficient word searching
 * 
 * Time Complexities:
 * - Insert: O(m) where m is word length
 * - Search: O(m) where m is word length
 * - Prefix Search: O(m + k) where k is number of words with that prefix
 * 
 * Space Complexity: O(ALPHABET_SIZE * m * n) where n is number of words
 */
class Trie {
private:
    TrieNode* root;

    void collectWords(TrieNode* node, string& currentWord, vector<string>& results, int limit);
    void collectFileIds(TrieNode* node, set<int>& allFileIds);

public:
    Trie();
    ~Trie();

    void insert(const string& word, int fileId);
    vector<int> search(const string& word);
    bool startsWith(const string& prefix);
    vector<int> searchByPrefix(const string& prefix);
    vector<string> autocomplete(const string& prefix, int limit = 10);
    int getWordFrequency(const string& word);
    void clear();
};

#endif // TRIE_H
