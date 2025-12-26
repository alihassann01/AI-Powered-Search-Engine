#ifndef STRING_MATCHER_H
#define STRING_MATCHER_H

#include <string>
#include <vector>

using namespace std;

/**
 * StringMatcher - Pattern matching algorithms for exact phrase search
 * 
 * DSA Concepts:
 * 1. KMP (Knuth-Morris-Pratt) Algorithm - O(n + m)
 * 2. Rabin-Karp Algorithm - O(n + m) average
 * 3. Boyer-Moore Algorithm - O(n/m) best case
 */
class StringMatcher {
private:
    static const int PRIME = 101;
    static const int BASE = 256;

    vector<int> computeLPSArray(const string& pattern);
    long long computeHash(const string& str, int len);

public:
    vector<int> KMPSearch(const string& text, const string& pattern);
    vector<int> RabinKarpSearch(const string& text, const string& pattern);
    vector<int> BoyerMooreSearch(const string& text, const string& pattern);
    vector<int> searchIgnoreCase(const string& text, const string& pattern);
    int countOccurrences(const string& text, const string& pattern);
    int findFirst(const string& text, const string& pattern);
};

#endif // STRING_MATCHER_H
