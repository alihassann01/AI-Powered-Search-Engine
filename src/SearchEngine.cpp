#include "../header/SearchEngine.h"
#include <iostream>
#include <cmath>
#include <tuple>

// ==================== Helper Function ====================

/**
 * Extract ONE sentence containing the query word
 * Returns a single sentence with max 150 characters
 * 
 * @param text The full line/paragraph text
 * @param query The search query
 * @return A single sentence containing the query
 */
string extractSentenceSnippet(const string& text, const string& query) {
    if (text.empty()) return "";
    
    const int MAX_SENTENCE_LENGTH = 150;
    
    string lowerText = Utils::toLowerCase(text);
    string lowerQuery = Utils::toLowerCase(query);
    
    // Find the position of the query in the text
    size_t queryPos = lowerText.find(lowerQuery);
    if (queryPos == string::npos) {
        // Try to find any word from the query
        vector<string> queryWords = Utils::tokenize(query);
        for (const string& word : queryWords) {
            if (word.length() >= 3) {  // Only search for meaningful words
                queryPos = lowerText.find(Utils::toLowerCase(word));
                if (queryPos != string::npos) break;
            }
        }
    }
    
    // If query not found, return first 150 chars
    if (queryPos == string::npos) {
        if (text.length() <= MAX_SENTENCE_LENGTH) return text;
        size_t cutPos = text.rfind(' ', MAX_SENTENCE_LENGTH);
        if (cutPos == string::npos) cutPos = MAX_SENTENCE_LENGTH;
        return text.substr(0, cutPos) + "...";
    }
    
    // Find sentence START (look for . ! ? before query)
    size_t sentenceStart = 0;
    for (size_t i = queryPos; i > 0; i--) {
        char c = text[i - 1];
        if (c == '.' || c == '!' || c == '?') {
            sentenceStart = i;
            break;
        }
    }
    // Skip leading whitespace
    while (sentenceStart < text.length() && isspace(text[sentenceStart])) {
        sentenceStart++;
    }
    
    // Find sentence END (look for . ! ? after query)
    size_t sentenceEnd = text.length();
    for (size_t i = queryPos; i < text.length(); i++) {
        char c = text[i];
        if (c == '.' || c == '!' || c == '?') {
            sentenceEnd = i + 1;
            break;
        }
    }
    
    // Extract the sentence
    string sentence = text.substr(sentenceStart, sentenceEnd - sentenceStart);
    
    // Trim whitespace
    size_t start = sentence.find_first_not_of(" \t\r\n");
    size_t end = sentence.find_last_not_of(" \t\r\n");
    if (start != string::npos && end != string::npos) {
        sentence = sentence.substr(start, end - start + 1);
    }
    
    // If sentence is too long, truncate centered on query
    if (sentence.length() > MAX_SENTENCE_LENGTH) {
        // Find query position in extracted sentence
        string lowerSentence = Utils::toLowerCase(sentence);
        size_t qPos = lowerSentence.find(lowerQuery);
        if (qPos == string::npos) qPos = sentence.length() / 2;
        
        // Calculate window
        int halfLen = MAX_SENTENCE_LENGTH / 2;
        int windowStart = max(0, (int)qPos - halfLen);
        int windowEnd = min((int)sentence.length(), windowStart + MAX_SENTENCE_LENGTH);
        
        // Don't cut in middle of words
        while (windowStart > 0 && sentence[windowStart] != ' ') windowStart--;
        while (windowEnd < (int)sentence.length() && sentence[windowEnd] != ' ') windowEnd++;
        
        string result = "";
        if (windowStart > 0) result = "...";
        result += sentence.substr(windowStart, windowEnd - windowStart);
        if (windowEnd < (int)sentence.length()) result += "...";
        
        // Trim
        start = result.find_first_not_of(" \t");
        end = result.find_last_not_of(" \t");
        if (start != string::npos && end != string::npos) {
            return result.substr(start, end - start + 1);
        }
        return result;
    }
    
    return sentence;
}

// ==================== Private Methods ====================

/**
 * Index a file's content into Trie, InvertedIndex, and WordGraph
 * Time Complexity: O(n) where n is number of words
 */
void SearchEngine::indexFile(int fileId) {
    string content = fileManager.getContent(fileId);
    vector<string> words = Utils::tokenize(content);
    
    for (const string& word : words) {
        trie.insert(word, fileId);
    }
    
    invertedIndex.addDocument(fileId, words);
    wordGraph.addDocumentWords(fileId, words);  // Add to graph
}

/**
 * Remove file from indices
 */
void SearchEngine::unindexFile(int fileId) {
    invertedIndex.removeDocument(fileId);
    wordGraph.removeDocument(fileId);  // Remove from graph
}

/**
 * Get files to search based on selection
 */
vector<int> SearchEngine::getSearchableFiles() {
    if (searchAllFiles || selectedFiles.empty()) {
        return fileManager.getAllFileIds();
    }
    return vector<int>(selectedFiles.begin(), selectedFiles.end());
}

// ==================== Constructor ====================

SearchEngine::SearchEngine() : searchAllFiles(true) {}

// ==================== File Management ====================

/**
 * Add a file and index it
 */
int SearchEngine::addFile(const string& filePath) {
    int fileId = fileManager.addFile(filePath);
    if (fileId >= 0) {
        indexFile(fileId);
        cout << "File added and indexed: " << Utils::getFileName(filePath) 
             << " (ID: " << fileId << ")" << endl;
    }
    return fileId;
}

/**
 * Add multiple files
 */
vector<int> SearchEngine::addFiles(const vector<string>& filePaths) {
    vector<int> ids;
    for (const string& path : filePaths) {
        ids.push_back(addFile(path));
    }
    return ids;
}

/**
 * Remove a file
 */
bool SearchEngine::removeFile(int fileId) {
    if (fileManager.removeFile(fileId)) {
        unindexFile(fileId);
        selectedFiles.erase(fileId);
        cout << "File removed: ID " << fileId << endl;
        return true;
    }
    return false;
}

int SearchEngine::getFileCount() {
    return fileManager.getFileCount();
}

int SearchEngine::getMaxFiles() {
    return fileManager.getMaxFiles();
}

int SearchEngine::getGraphEdgeCount(){
    return wordGraph.getEdgeCount();
}

int SearchEngine::getGraphNodeCount(){
    return wordGraph.getNodeCount();
}

vector<FileInfo> SearchEngine::getAllFiles() {
    return fileManager.getAllFiles();
}

// ==================== File Selection ====================

void SearchEngine::selectFile(int fileId) {
    if (fileManager.isFileLoaded(fileId)) {
        selectedFiles.insert(fileId);
        searchAllFiles = false;
    }
}

void SearchEngine::deselectFile(int fileId) {
    selectedFiles.erase(fileId);
    if (selectedFiles.empty()) {
        searchAllFiles = true;
    }
}

void SearchEngine::selectAllFiles() {
    searchAllFiles = true;
    selectedFiles.clear();
}

void SearchEngine::clearSelection() {
    selectedFiles.clear();
    searchAllFiles = true;
}

set<int> SearchEngine::getSelectedFiles() {
    return selectedFiles;
}

int SearchEngine::getSelectedCount() {
    return searchAllFiles ? fileManager.getFileCount() : selectedFiles.size();
}

// ==================== Search Functions ====================

/**
 * Main search function with SMART MATCHING
 * 
 * Smart Features:
 * - Stemming: "structure" finds "structures", "structured", etc.
 * - Substring: "algo" finds "algorithm"
 * - Case-insensitive matching
 */
vector<SearchResult> SearchEngine::search(const string& query) {
    vector<SearchResult> results;
    
    if (query.empty()) return results;
    
    vector<string> queryWords = Utils::tokenize(query);
    if (queryWords.empty()) return results;
    
    string lowerQuery = Utils::toLowerCase(query);
    
    vector<string> queryStems;
    for (const string& word : queryWords) {
        queryStems.push_back(Utils::stem(word));
    }
    
    vector<int> filesToSearch = getSearchableFiles();
    int totalDocs = fileManager.getFileCount();
    
    for (int fileId : filesToSearch) {
        string content = fileManager.getContent(fileId);
        string lowerContent = Utils::toLowerCase(content);
        
        vector<int> matchPositions;
        double bonus = 0.0;
        
        // 1. Exact phrase match
        vector<int> exactMatches = stringMatcher.searchIgnoreCase(content, query);
        if (!exactMatches.empty()) {
            matchPositions.insert(matchPositions.end(), exactMatches.begin(), exactMatches.end());
            bonus += 0.5;
        }
        
        // 2. Search for each query word and its variations
        for (size_t i = 0; i < queryWords.size(); i++) {
            const string& word = queryWords[i];
            const string& stem = queryStems[i];
            
            vector<int> wordMatches = stringMatcher.searchIgnoreCase(content, word);
            matchPositions.insert(matchPositions.end(), wordMatches.begin(), wordMatches.end());
            
            if (wordMatches.empty()) {
                vector<string> contentWords = Utils::tokenize(content);
                for (const string& contentWord : contentWords) {
                    if (Utils::stem(contentWord) == stem) {
                        vector<int> stemMatches = stringMatcher.searchIgnoreCase(content, contentWord);
                        matchPositions.insert(matchPositions.end(), stemMatches.begin(), stemMatches.end());
                        bonus += 0.3;
                        break;
                    }
                }
            }
            
            // 3. Substring matching
            if (word.length() >= 3) {
                size_t pos = 0;
                while ((pos = lowerContent.find(Utils::toLowerCase(word), pos)) != string::npos) {
                    bool alreadyCounted = false;
                    for (int mp : matchPositions) {
                        if (abs(mp - (int)pos) < (int)word.length()) {
                            alreadyCounted = true;
                            break;
                        }
                    }
                    if (!alreadyCounted) {
                        matchPositions.push_back(pos);
                        bonus += 0.1;
                    }
                    pos += word.length();
                }
            }
        }
        
        if (matchPositions.empty()) continue;
        
        sort(matchPositions.begin(), matchPositions.end());
        matchPositions.erase(unique(matchPositions.begin(), matchPositions.end()), matchPositions.end());
        
        // Calculate TF-IDF score
        double totalScore = 0.0;
        int docWordCount = fileManager.getWordCount(fileId);
        
        for (const string& word : queryWords) {
            int termFreq = invertedIndex.getTermFrequency(word, fileId);
            int docFreq = invertedIndex.getDocumentFrequency(word);
            
            if (termFreq == 0) {
                string wordStem = Utils::stem(word);
                vector<string> contentWords = Utils::tokenize(content);
                for (const string& cw : contentWords) {
                    if (Utils::stem(cw) == wordStem) {
                        termFreq = invertedIndex.getTermFrequency(cw, fileId);
                        docFreq = invertedIndex.getDocumentFrequency(cw);
                        break;
                    }
                }
            }
            
            if (docFreq > 0) {
                double tfidf = ranker.calculateTFIDF(termFreq, docWordCount, totalDocs, docFreq);
                totalScore += tfidf;
            }
        }
        
        totalScore += bonus;
        totalScore += matchPositions.size() * 0.1;
        
        // Get matched lines with relevance scoring
        // Store as: {relevance_score, {line_number, snippet}}
        vector<tuple<double, int, string>> scoredLines;
        vector<string> lines = fileManager.getLines(fileId);
        
        for (int lineIdx = 0; lineIdx < lines.size(); lineIdx++) {
            string lowerLine = Utils::toLowerCase(lines[lineIdx]);
            double lineRelevance = 0.0;
            bool lineMatches = false;
            
            // Check for exact full query match (highest relevance)
            if (lowerLine.find(lowerQuery) != string::npos) {
                lineMatches = true;
                lineRelevance = 100.0;  // Exact match gets highest score
            } else {
                // Check for individual word matches
                int wordsFound = 0;
                for (const string& word : queryWords) {
                    if (lowerLine.find(Utils::toLowerCase(word)) != string::npos) {
                        lineMatches = true;
                        wordsFound++;
                        lineRelevance += 10.0;  // Each word match adds score
                    } else {
                        // Check stem matches
                        string wordStem = Utils::stem(word);
                        vector<string> lineWords = Utils::tokenize(lines[lineIdx]);
                        for (const string& lw : lineWords) {
                            if (Utils::stem(lw) == wordStem) {
                                lineMatches = true;
                                wordsFound++;
                                lineRelevance += 5.0;  // Stem match gets lower score
                                break;
                            }
                        }
                    }
                }
            }
            
            if (lineMatches) {
                // Extract the COMPLETE sentence containing the query
                string snippet = extractSentenceSnippet(lines[lineIdx], query);
                scoredLines.push_back({lineRelevance, lineIdx + 1, snippet});
            }
        }
        
        // Sort by relevance (highest first)
        sort(scoredLines.begin(), scoredLines.end(), 
            [](const auto& a, const auto& b) { return get<0>(a) > get<0>(b); });
        
        // Convert to matchedLines format
        vector<pair<int, string>> matchedLines;
        for (const auto& scored : scoredLines) {
            matchedLines.push_back({get<1>(scored), get<2>(scored)});
        }
        
        if (matchedLines.empty()) continue;
        
        SearchResult result;
        result.fileId = fileId;
        result.fileName = fileManager.getFileName(fileId);
        result.filePath = fileManager.getFilePath(fileId);
        result.relevanceScore = totalScore;
        result.matchedLines = matchedLines;
        result.matchCount = matchPositions.size();
        result.totalWords = docWordCount;
        
        results.push_back(result);
    }
    
    return ranker.rankResults(results);
}

/**
 * Autocomplete suggestions
 */
vector<string> SearchEngine::autocomplete(const string& prefix) {
    return trie.autocomplete(Utils::toLowerCase(prefix), 10);
}

/**
 * Search for exact phrase match
 */
vector<SearchResult> SearchEngine::searchExactPhrase(const string& phrase) {
    vector<SearchResult> results;
    vector<int> filesToSearch = getSearchableFiles();
    
    for (int fileId : filesToSearch) {
        string content = fileManager.getContent(fileId);
        vector<int> positions = stringMatcher.searchIgnoreCase(content, phrase);
        
        if (!positions.empty()) {
            SearchResult result;
            result.fileId = fileId;
            result.fileName = fileManager.getFileName(fileId);
            result.filePath = fileManager.getFilePath(fileId);
            result.matchCount = positions.size();
            result.matchedLines = fileManager.getLinesContaining(fileId, phrase);
            result.relevanceScore = positions.size();
            result.totalWords = fileManager.getWordCount(fileId);
            
            results.push_back(result);
        }
    }
    
    return ranker.rankResults(results);
}

/**
 * Print statistics including graph info
 */
void SearchEngine::printStats() {
    cout << "\n=== Search Engine Statistics ===" << endl;
    cout << "Files loaded: " << fileManager.getFileCount() << "/" << getMaxFiles() << endl;
    cout << "Vocabulary size: " << invertedIndex.getVocabularySize() << " words" << endl;
    cout << "Graph nodes: " << wordGraph.getNodeCount() << " | Graph edges: " << wordGraph.getEdgeCount() << endl;
    cout << "Files selected: " << (searchAllFiles ? "All" : to_string(selectedFiles.size())) << endl;
    cout << "================================" << endl;
}

/**
 * Clear all files and reset the search engine
 */
void SearchEngine::clear() {
    fileManager.clear();
    trie.clear();
    invertedIndex.clear();
    wordGraph.clear();  // Clear graph
    selectedFiles.clear();
    searchAllFiles = true;
    cout << "All files cleared. Search engine reset." << endl;
}

// ==================== Graph-based Features ====================

/**
 * Find related words using BFS on the word graph
 * Returns words that commonly appear with the given word
 * 
 * DSA: Breadth-First Search (BFS)
 */
vector<string> SearchEngine::findRelatedWords(const string& word, int maxResults) {
    string lowerWord = Utils::toLowerCase(word);
    
    // Get related words using BFS
    vector<pair<string, int>> related = wordGraph.findRelatedWordsBFS(lowerWord, 2);
    
    // Extract just the words
    vector<string> result;
    for (int i = 0; i < min((int)related.size(), maxResults); i++) {
        result.push_back(related[i].first);
    }
    
    return result;
}

/**
 * Find similar documents using Jaccard similarity
 * Returns document IDs with similarity scores
 * 
 * DSA: Graph-based document similarity
 */
vector<pair<int, double>> SearchEngine::findSimilarDocuments(int fileId, int topK) {
    return wordGraph.findSimilarDocuments(fileId, topK);
}

// ==================== AI Analysis Features ====================

/**
 * Check if Ollama AI server is available
 */
bool SearchEngine::isAIAvailable() {
    OllamaClient client;
    return client.isServerRunning();
}

/**
 * Analyze search results with AI (Lfm2-1.2B via Ollama)
 * Generates a 2-3 sentence summary of the matched content
 * 
 * @param query The user's search query
 * @param results The search results to analyze
 * @return AI-generated summary
 */
string SearchEngine::analyzeWithAI(const string& query, const vector<SearchResult>& results) {
    if (results.empty()) {
        return "No results to analyze.";
    }
    
    // Collect matched content from results
    stringstream context;
    int contentAdded = 0;
    
    for (const SearchResult& result : results) {
        if (contentAdded >= 5) break; // Limit to top 5 results
        
        context << "From " << result.fileName << ":\n";
        
        // Add matched lines
        int linesAdded = 0;
        for (const auto& line : result.matchedLines) {
            if (linesAdded >= 3) break; // Limit lines per file
            context << "- " << line.second << "\n";
            linesAdded++;
        }
        context << "\n";
        contentAdded++;
    }
    
    // Call Ollama for AI analysis
    OllamaClient client;
    
    if (!client.isServerRunning()) {
        return "Error: Ollama server is not running. Please start Ollama first.";
    }
    
    return client.generateSummary(query, context.str());
}
