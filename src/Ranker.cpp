 #include "../header/Ranker.h"

// ==================== SearchResult Implementation ====================

bool SearchResult::operator<(const SearchResult& other) const {
    return relevanceScore < other.relevanceScore;
}

bool SearchResult::operator>(const SearchResult& other) const {
    return relevanceScore > other.relevanceScore;
}

// ==================== Ranker Implementation ====================

/**
 * Calculate Term Frequency (TF)
 * Formula: TF = count(term in doc) / total_terms_in_doc
 * Time Complexity: O(1)
 */
double Ranker::calculateTF(int termFrequency, int totalTermsInDoc) {
    if (totalTermsInDoc == 0) return 0.0;
    return (double)termFrequency / totalTermsInDoc;
}

/**
 * Calculate Inverse Document Frequency (IDF)
 * Formula: IDF = log(total_docs / docs_containing_term)
 * Time Complexity: O(1)
 */
double Ranker::calculateIDF(int totalDocuments, int docsContainingTerm) {
    if (docsContainingTerm == 0) return 0.0;
    return log10((double)totalDocuments / docsContainingTerm);
}

/**
 * Calculate TF-IDF score for a term in a document
 * Time Complexity: O(1)
 */
double Ranker::calculateTFIDF(int termFrequency, int totalTermsInDoc,
                              int totalDocuments, int docsContainingTerm) {
    double tf = calculateTF(termFrequency, totalTermsInDoc);
    double idf = calculateIDF(totalDocuments, docsContainingTerm);
    return tf * idf;
}

/**
 * Calculate combined TF-IDF score for multiple query terms
 * Time Complexity: O(k) where k is number of query terms
 */
double Ranker::calculateCombinedScore(const vector<double>& termScores) {
    double totalScore = 0.0;
    for (double score : termScores) {
        totalScore += score;
    }
    return totalScore;
}

/**
 * Rank results using Max Heap (Priority Queue)
 * Time Complexity: O(n log n)
 * Space Complexity: O(n)
 */
vector<SearchResult> Ranker::rankResults(vector<SearchResult>& results) {
    priority_queue<SearchResult> maxHeap;
    
    for (const SearchResult& result : results) {
        maxHeap.push(result);
    }
    
    vector<SearchResult> rankedResults;
    while (!maxHeap.empty()) {
        rankedResults.push_back(maxHeap.top());
        maxHeap.pop();
    }
    
    return rankedResults;
}

/**
 * Get top-K results using efficient heap-based selection
 * Time Complexity: O(n log k)
 * Space Complexity: O(k)
 */
vector<SearchResult> Ranker::getTopK(vector<SearchResult>& results, int k) {
    if (k >= results.size()) {
        return rankResults(results);
    }
    
    auto cmp = [](const SearchResult& a, const SearchResult& b) {
        return a.relevanceScore > b.relevanceScore;
    };
    priority_queue<SearchResult, vector<SearchResult>, decltype(cmp)> minHeap(cmp);
    
    for (const SearchResult& result : results) {
        if (minHeap.size() < k) {
            minHeap.push(result);
        } else if (result.relevanceScore > minHeap.top().relevanceScore) {
            minHeap.pop();
            minHeap.push(result);
        }
    }
    
    vector<SearchResult> topK;
    while (!minHeap.empty()) {
        topK.push_back(minHeap.top());
        minHeap.pop();
    }
    
    reverse(topK.begin(), topK.end());
    
    return topK;
}

/**
 * BM25 ranking (improved TF-IDF variant)
 * Time Complexity: O(1)
 */
double Ranker::calculateBM25(int termFrequency, int docLength, double avgDocLength,
                             int totalDocuments, int docsContainingTerm,
                             double k1, double b) {
    double idf = log((totalDocuments - docsContainingTerm + 0.5) / 
                    (docsContainingTerm + 0.5) + 1.0);
    
    double tf = (double)termFrequency;
    double lengthNorm = 1 - b + b * (docLength / avgDocLength);
    double tfComponent = (tf * (k1 + 1)) / (tf + k1 * lengthNorm);
    
    return idf * tfComponent;
}
