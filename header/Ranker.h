#ifndef RANKER_H
#define RANKER_H

#include <string>
#include <vector>
#include <cmath>
#include <queue>
#include <algorithm>

using namespace std;

/**
 * SearchResult - Stores search result with relevance score
 */
struct SearchResult {
    int fileId;
    string fileName;
    string filePath;
    double relevanceScore;
    vector<pair<int, string>> matchedLines;
    int matchCount;
    int totalWords;

    bool operator<(const SearchResult& other) const;
    bool operator>(const SearchResult& other) const;
};

/**
 * Ranker - TF-IDF based relevance ranking
 * 
 * DSA Concepts:
 * 1. TF-IDF scoring algorithm
 * 2. Max Heap (Priority Queue) for sorting
 * 3. BM25 ranking variant
 */
class Ranker {
private:
    double calculateTF(int termFrequency, int totalTermsInDoc);
    double calculateIDF(int totalDocuments, int docsContainingTerm);

public:
    double calculateTFIDF(int termFrequency, int totalTermsInDoc,
                          int totalDocuments, int docsContainingTerm);
    double calculateCombinedScore(const vector<double>& termScores);
    vector<SearchResult> rankResults(vector<SearchResult>& results);
    vector<SearchResult> getTopK(vector<SearchResult>& results, int k);
    double calculateBM25(int termFrequency, int docLength, double avgDocLength,
                         int totalDocuments, int docsContainingTerm,
                         double k1 = 1.5, double b = 0.75);
};

#endif // RANKER_H
