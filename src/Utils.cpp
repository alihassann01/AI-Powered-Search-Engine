#include "../header/Utils.h"

/**
 * Convert string to lowercase for case-insensitive searching
 * Time Complexity: O(n) where n is string length
 */
string Utils::toLowerCase(const string& str) {
    string result = str;
    transform(result.begin(), result.end(), result.begin(), ::tolower);
    return result;
}

/**
 * Remove punctuation from string for cleaner word extraction
 * Time Complexity: O(n)
 */
string Utils::removePunctuation(const string& str) {
    string result;
    for (char c : str) {
        if (isalnum(c) || isspace(c)) {
            result += c;
        }
    }
    return result;
}

/**
 * Trim whitespace from both ends of string
 * Time Complexity: O(n)
 */
string Utils::trim(const string& str) {
    size_t start = str.find_first_not_of(" \t\n\r");
    if (start == string::npos) return "";
    size_t end = str.find_last_not_of(" \t\n\r");
    return str.substr(start, end - start + 1);
}

/**
 * Tokenize string into words
 * Uses stringstream for efficient splitting
 * Time Complexity: O(n)
 */
vector<string> Utils::tokenize(const string& text) {
    vector<string> tokens;
    string cleanText = removePunctuation(toLowerCase(text));
    stringstream ss(cleanText);
    string word;
    
    while (ss >> word) {
        if (!word.empty()) {
            tokens.push_back(word);
        }
    }
    return tokens;
}

/**
 * Read file content into string
 * Supports .txt and .docx files using FileParser
 * Time Complexity: O(n) where n is file size
 */
string Utils::readFile(const string& filePath) {
    if (!fileExists(filePath)) {
        cerr << "Error: Could not open file: " << filePath << endl;
        return "";
    }
    
    // Use FileParser for multi-format support
    return FileParser::parseFile(filePath);
}

/**
 * Read file line by line into vector
 * Time Complexity: O(n)
 */
vector<string> Utils::readFileLines(const string& filePath) {
    vector<string> lines;
    
    // Get content using FileParser
    string content = readFile(filePath);
    if (content.empty()) return lines;
    
    // Split into lines
    stringstream ss(content);
    string line;
    while (getline(ss, line)) {
        lines.push_back(line);
    }
    
    return lines;
}

/**
 * Check if file exists and is readable
 */
bool Utils::fileExists(const string& filePath) {
    ifstream file(filePath);
    return file.good();
}

/**
 * Extract filename from full path
 */
string Utils::getFileName(const string& filePath) {
    size_t lastSlash = filePath.find_last_of("/\\");
    if (lastSlash != string::npos) {
        return filePath.substr(lastSlash + 1);
    }
    return filePath;
}

/**
 * Get file extension
 */
string Utils::getFileExtension(const string& filePath) {
    size_t dotPos = filePath.rfind('.');
    if (dotPos == string::npos) return "";
    string ext = filePath.substr(dotPos + 1);
    transform(ext.begin(), ext.end(), ext.begin(), ::tolower);
    return ext;
}

/**
 * Get human-readable file type description
 * Only supports .txt and .docx files
 */
string Utils::getFileTypeDescription(const string& filePath) {
    string ext = getFileExtension(filePath);
    
    if (ext == "txt") return "Text";
    if (ext == "docx") return "Word";
    
    return "Unknown";
}

/**
 * Clear console screen
 */
void Utils::clearScreen() {
    #ifdef _WIN32
        system("cls");
    #else
        system("clear");
    #endif
}

// ==================== STEMMING ALGORITHM ====================

/**
 * Porter Stemmer - Reduces words to their root/stem form
 * 
 * DSA Concept: String manipulation algorithm for linguistic processing
 * 
 * Examples:
 * - "structures" -> "structur"
 * - "structure"  -> "structur"  
 * - "searching"  -> "search"
 * - "searches"   -> "search"
 * - "running"    -> "run"
 * 
 * Time Complexity: O(n) where n is word length
 */
string Utils::stem(const string& word) {
    if (word.length() < 3) return word;
    
    string result = toLowerCase(word);
    
    // Step 1: Remove common suffixes
    // Plural forms: -s, -es, -ies
    if (result.length() > 4 && result.substr(result.length() - 3) == "ies") {
        result = result.substr(0, result.length() - 3) + "y";
    } else if (result.length() > 3 && result.substr(result.length() - 2) == "es") {
        result = result.substr(0, result.length() - 2);
    } else if (result.length() > 2 && result[result.length() - 1] == 's' && 
               result[result.length() - 2] != 's') {
        result = result.substr(0, result.length() - 1);
    }
    
    // Step 2: Remove -ed, -ing endings
    if (result.length() > 4 && result.substr(result.length() - 3) == "ing") {
        result = result.substr(0, result.length() - 3);
    } else if (result.length() > 3 && result.substr(result.length() - 2) == "ed") {
        result = result.substr(0, result.length() - 2);
    }
    
    // Step 3: Remove -ly, -ment, -ness, -tion, -ation
    if (result.length() > 5 && result.substr(result.length() - 5) == "ation") {
        result = result.substr(0, result.length() - 5);
    } else if (result.length() > 4 && result.substr(result.length() - 4) == "tion") {
        result = result.substr(0, result.length() - 4);
    } else if (result.length() > 4 && result.substr(result.length() - 4) == "ness") {
        result = result.substr(0, result.length() - 4);
    } else if (result.length() > 4 && result.substr(result.length() - 4) == "ment") {
        result = result.substr(0, result.length() - 4);
    } else if (result.length() > 2 && result.substr(result.length() - 2) == "ly") {
        result = result.substr(0, result.length() - 2);
    }
    
    // Step 4: Remove -er, -or endings
    if (result.length() > 3 && (result.substr(result.length() - 2) == "er" ||
                                 result.substr(result.length() - 2) == "or")) {
        result = result.substr(0, result.length() - 2);
    }
    
    // Step 5: Remove -ful, -less, -able, -ible
    if (result.length() > 4 && result.substr(result.length() - 4) == "able") {
        result = result.substr(0, result.length() - 4);
    } else if (result.length() > 4 && result.substr(result.length() - 4) == "ible") {
        result = result.substr(0, result.length() - 4);
    } else if (result.length() > 4 && result.substr(result.length() - 4) == "less") {
        result = result.substr(0, result.length() - 4);
    } else if (result.length() > 3 && result.substr(result.length() - 3) == "ful") {
        result = result.substr(0, result.length() - 3);
    }
    
    return result;
}

/**
 * Check if two words have the same stem (are related)
 * Time Complexity: O(n + m) where n, m are word lengths
 */
bool Utils::areSameRoot(const string& word1, const string& word2) {
    return stem(word1) == stem(word2);
}

/**
 * Check if word1 contains word2 as substring (or vice versa)
 * Also checks if they share the same stem
 * Time Complexity: O(n * m)
 */
bool Utils::areRelatedWords(const string& word1, const string& word2) {
    string lower1 = toLowerCase(word1);
    string lower2 = toLowerCase(word2);
    
    // Check exact match
    if (lower1 == lower2) return true;
    
    // Check if one is substring of other
    if (lower1.find(lower2) != string::npos || lower2.find(lower1) != string::npos) {
        return true;
    }
    
    // Check if same stem
    return areSameRoot(word1, word2);
}

/**
 * Calculate similarity score between two words (0.0 to 1.0)
 * Uses multiple factors: exact match, substring, stem, prefix
 * Time Complexity: O(n * m)
 */
double Utils::wordSimilarity(const string& word1, const string& word2) {
    string lower1 = toLowerCase(word1);
    string lower2 = toLowerCase(word2);
    
    // Exact match
    if (lower1 == lower2) return 1.0;
    
    // Same stem
    if (stem(lower1) == stem(lower2)) return 0.9;
    
    // One is substring of other
    if (lower1.find(lower2) != string::npos) {
        return 0.8 * ((double)lower2.length() / lower1.length());
    }
    if (lower2.find(lower1) != string::npos) {
        return 0.8 * ((double)lower1.length() / lower2.length());
    }
    
    // Share common prefix (at least 3 chars)
    int commonPrefix = 0;
    int minLen = min(lower1.length(), lower2.length());
    for (int i = 0; i < minLen; i++) {
        if (lower1[i] == lower2[i]) commonPrefix++;
        else break;
    }
    if (commonPrefix >= 3) {
        return 0.5 * ((double)commonPrefix / max(lower1.length(), lower2.length()));
    }
    
    return 0.0;
}

/**
 * Get all related words from a vocabulary
 * Returns words that have same stem or contain query as substring
 */
vector<string> Utils::getRelatedWords(const string& query, const vector<string>& vocabulary) {
    vector<string> related;
    
    for (const string& word : vocabulary) {
        if (areRelatedWords(query, word)) {
            related.push_back(word);
        }
    }
    
    return related;
}
