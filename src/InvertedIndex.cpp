#include "../header/InvertedIndex.h"

// ==================== Posting Implementation ====================

Posting::Posting(int id, int freq) : fileId(id), frequency(freq) {}

// ==================== InvertedIndex Implementation ====================

InvertedIndex::InvertedIndex() : totalDocuments(0) {}

/**
 * Add a document to the inverted index
 * Time Complexity: O(n) where n is number of words
 */
void InvertedIndex::addDocument(int fileId, const vector<string>& words) {
    documentLengths[fileId] = words.size();
    totalDocuments++;
    
    for (int pos = 0; pos < words.size(); pos++) {
        const string& word = words[pos];
        
        if (index[word].find(fileId) == index[word].end()) {
            index[word][fileId] = Posting(fileId, 0);
        }
        
        index[word][fileId].frequency++;
        index[word][fileId].positions.push_back(pos);
    }
}

/**
 * Remove a document from the index
 * Time Complexity: O(V) where V is vocabulary size
 */
void InvertedIndex::removeDocument(int fileId) {
    for (auto& pair : index) {
        pair.second.erase(fileId);
    }
    documentLengths.erase(fileId);
    totalDocuments--;
}

/**
 * Get all files containing a specific word
 * Time Complexity: O(1) average + O(k) for result
 */
vector<pair<int, int>> InvertedIndex::getFilesContaining(const string& word) {
    vector<pair<int, int>> results;
    
    auto it = index.find(word);
    if (it != index.end()) {
        for (const auto& posting : it->second) {
            results.push_back({posting.first, posting.second.frequency});
        }
    }
    
    return results;
}

/**
 * Get posting for a specific word and file
 */
const Posting* InvertedIndex::getPosting(const string& word, int fileId) {
    auto wordIt = index.find(word);
    if (wordIt != index.end()) {
        auto fileIt = wordIt->second.find(fileId);
        if (fileIt != wordIt->second.end()) {
            return &(fileIt->second);
        }
    }
    return nullptr;
}

/**
 * Get term frequency for a word in a specific file
 */
int InvertedIndex::getTermFrequency(const string& word, int fileId) {
    auto wordIt = index.find(word);
    if (wordIt != index.end()) {
        auto fileIt = wordIt->second.find(fileId);
        if (fileIt != wordIt->second.end()) {
            return fileIt->second.frequency;
        }
    }
    return 0;
}

/**
 * Get document frequency (number of files containing the word)
 */
int InvertedIndex::getDocumentFrequency(const string& word) {
    auto it = index.find(word);
    return (it != index.end()) ? it->second.size() : 0;
}

/**
 * Get document length
 */
int InvertedIndex::getDocumentLength(int fileId) {
    auto it = documentLengths.find(fileId);
    return (it != documentLengths.end()) ? it->second : 0;
}

/**
 * Get total number of documents
 */
int InvertedIndex::getTotalDocuments() const {
    return totalDocuments;
}

/**
 * Get vocabulary size
 */
int InvertedIndex::getVocabularySize() const {
    return index.size();
}

/**
 * Get positions of a word in a file
 */
vector<int> InvertedIndex::getWordPositions(const string& word, int fileId) {
    auto wordIt = index.find(word);
    if (wordIt != index.end()) {
        auto fileIt = wordIt->second.find(fileId);
        if (fileIt != wordIt->second.end()) {
            return fileIt->second.positions;
        }
    }
    return {};
}

/**
 * Check if a phrase exists in a file
 * Time Complexity: O(p * m)
 */
bool InvertedIndex::phraseExistsInFile(const vector<string>& phrase, int fileId) {
    if (phrase.empty()) return false;
    
    vector<int> firstWordPositions = getWordPositions(phrase[0], fileId);
    if (firstWordPositions.empty()) return false;
    
    for (int startPos : firstWordPositions) {
        bool matches = true;
        
        for (int i = 1; i < phrase.size() && matches; i++) {
            vector<int> wordPositions = getWordPositions(phrase[i], fileId);
            
            bool foundAtPosition = false;
            for (int pos : wordPositions) {
                if (pos == startPos + i) {
                    foundAtPosition = true;
                    break;
                }
            }
            
            if (!foundAtPosition) {
                matches = false;
            }
        }
        
        if (matches) return true;
    }
    
    return false;
}

/**
 * Get files containing all words (AND operation)
 * Time Complexity: O(k * m)
 */
set<int> InvertedIndex::getFilesContainingAll(const vector<string>& words) {
    if (words.empty()) return {};
    
    set<int> result;
    auto firstFiles = getFilesContaining(words[0]);
    for (const auto& p : firstFiles) {
        result.insert(p.first);
    }
    
    for (int i = 1; i < words.size() && !result.empty(); i++) {
        set<int> wordFiles;
        auto files = getFilesContaining(words[i]);
        for (const auto& p : files) {
            wordFiles.insert(p.first);
        }
        
        set<int> intersection;
        for (int fileId : result) {
            if (wordFiles.count(fileId)) {
                intersection.insert(fileId);
            }
        }
        result = intersection;
    }
    
    return result;
}

/**
 * Clear all data from the InvertedIndex
 */
void InvertedIndex::clear() {
    index.clear();
    documentLengths.clear();
    totalDocuments = 0;
}
