#ifndef INVERTED_INDEX_H
#define INVERTED_INDEX_H

#include <string>
#include <vector>
#include <unordered_map>
#include <set>
#include <utility>

using namespace std;

/**
 * Posting - Represents a word occurrence in a file
 */
struct Posting {
    int fileId;
    int frequency;
    vector<int> positions;

    Posting(int id = 0, int freq = 0);
};

/**
 * InvertedIndex - Maps words to documents containing them
 * 
 * DSA Concept: Hash-based Inverted Index
 * Time Complexities:
 * - Add document: O(n) where n is number of words
 * - Search word: O(1) average
 */
class InvertedIndex {
private:
    unordered_map<string, unordered_map<int, Posting>> index;
    unordered_map<int, int> documentLengths;
    int totalDocuments;

public:
    InvertedIndex();

    void addDocument(int fileId, const vector<string>& words);
    void removeDocument(int fileId);
    vector<pair<int, int>> getFilesContaining(const string& word);
    const Posting* getPosting(const string& word, int fileId);
    int getTermFrequency(const string& word, int fileId);
    int getDocumentFrequency(const string& word);
    int getDocumentLength(int fileId);
    int getTotalDocuments() const;
    int getVocabularySize() const;
    vector<int> getWordPositions(const string& word, int fileId);
    bool phraseExistsInFile(const vector<string>& phrase, int fileId);
    set<int> getFilesContainingAll(const vector<string>& words);
    void clear();
};

#endif // INVERTED_INDEX_H
