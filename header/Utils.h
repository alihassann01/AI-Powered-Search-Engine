#ifndef UTILS_H
#define UTILS_H

#include <string>
#include <vector>
#include <algorithm>
#include <sstream>
#include <cctype>
#include <fstream>
#include <iostream>
#include "FileParser.h"

using namespace std;

/**
 * Utility class containing helper functions for text processing
 * Used throughout the search engine for consistent text handling
 */
class Utils {
public:
    // String manipulation
    static string toLowerCase(const string& str);
    static string removePunctuation(const string& str);
    static string trim(const string& str);
    static vector<string> tokenize(const string& text);
    
    // File operations (now supports multiple formats!)
    static string readFile(const string& filePath);
    static vector<string> readFileLines(const string& filePath);
    static bool fileExists(const string& filePath);
    static string getFileName(const string& filePath);
    static string getFileExtension(const string& filePath);
    static string getFileTypeDescription(const string& filePath);
    
    // Console operations
    static void clearScreen();
    
    // Stemming Algorithm (Porter Stemmer)
    static string stem(const string& word);
    static bool areSameRoot(const string& word1, const string& word2);
    static bool areRelatedWords(const string& word1, const string& word2);
    static double wordSimilarity(const string& word1, const string& word2);
    static vector<string> getRelatedWords(const string& query, const vector<string>& vocabulary);
};

#endif // UTILS_H
