 #include "../header/StringMatcher.h"
#include <algorithm>

/**
 * Compute LPS (Longest Proper Prefix Suffix) array for KMP
 * Time Complexity: O(m) where m is pattern length
 */
vector<int> StringMatcher::computeLPSArray(const string& pattern) {
    int m = pattern.length();
    vector<int> lps(m, 0);
    
    int len = 0;
    int i = 1;
    
    while (i < m) {
        if (pattern[i] == pattern[len]) {
            len++;
            lps[i] = len;
            i++;
        } else {
            if (len != 0) {
                len = lps[len - 1];
            } else {
                lps[i] = 0;
                i++;
            }
        }
    }
    
    return lps;
}

/**
 * Compute hash value for Rabin-Karp
 */
long long StringMatcher::computeHash(const string& str, int len) {
    long long hash = 0;
    for (int i = 0; i < len; i++) {
        hash = (hash * BASE + str[i]) % PRIME;
    }
    return hash;
}

/**
 * KMP (Knuth-Morris-Pratt) Pattern Matching Algorithm
 * Time Complexity: O(n + m)
 * Space Complexity: O(m) for LPS array
 */
vector<int> StringMatcher::KMPSearch(const string& text, const string& pattern) {
    vector<int> result;
    int n = text.length();
    int m = pattern.length();
    
    if (m == 0 || m > n) return result;
    
    vector<int> lps = computeLPSArray(pattern);
    
    int i = 0;
    int j = 0;
    
    while (i < n) {
        if (pattern[j] == text[i]) {
            i++;
            j++;
        }
        
        if (j == m) {
            result.push_back(i - j);
            j = lps[j - 1];
        } else if (i < n && pattern[j] != text[i]) {
            if (j != 0) {
                j = lps[j - 1];
            } else {
                i++;
            }
        }
    }
    
    return result;
}

/**
 * Rabin-Karp Pattern Matching Algorithm
 * Time Complexity: O(n + m) average, O(nm) worst case
 */
vector<int> StringMatcher::RabinKarpSearch(const string& text, const string& pattern) {
    vector<int> result;
    int n = text.length();
    int m = pattern.length();
    
    if (m == 0 || m > n) return result;
    
    long long h = 1;
    for (int i = 0; i < m - 1; i++) {
        h = (h * BASE) % PRIME;
    }
    
    long long patternHash = 0;
    long long textHash = 0;
    
    for (int i = 0; i < m; i++) {
        patternHash = (patternHash * BASE + pattern[i]) % PRIME;
        textHash = (textHash * BASE + text[i]) % PRIME;
    }
    
    for (int i = 0; i <= n - m; i++) {
        if (patternHash == textHash) {
            bool match = true;
            for (int j = 0; j < m; j++) {
                if (text[i + j] != pattern[j]) {
                    match = false;
                    break;
                }
            }
            if (match) {
                result.push_back(i);
            }
        }
        
        if (i < n - m) {
            textHash = (BASE * (textHash - text[i] * h) + text[i + m]) % PRIME;
            if (textHash < 0) {
                textHash += PRIME;
            }
        }
    }
    
    return result;
}

/**
 * Boyer-Moore Bad Character Heuristic
 * Time Complexity: O(nm) worst case, O(n/m) best case
 */
vector<int> StringMatcher::BoyerMooreSearch(const string& text, const string& pattern) {
    vector<int> result;
    int n = text.length();
    int m = pattern.length();
    
    if (m == 0 || m > n) return result;
    
    vector<int> badChar(256, -1);
    for (int i = 0; i < m; i++) {
        badChar[(int)pattern[i]] = i;
    }
    
    int shift = 0;
    while (shift <= n - m) {
        int j = m - 1;
        
        while (j >= 0 && pattern[j] == text[shift + j]) {
            j--;
        }
        
        if (j < 0) {
            result.push_back(shift);
            if (shift + m < n) {
                shift += m - badChar[(int)text[shift + m]];
            } else {
                shift += 1;
            }
        } else {
            shift += max(1, j - badChar[(int)text[shift + j]]);
        }
    }
    
    return result;
}

/**
 * Case-insensitive search using KMP
 */
vector<int> StringMatcher::searchIgnoreCase(const string& text, const string& pattern) {
    string lowerText = text;
    string lowerPattern = pattern;
    
    for (char& c : lowerText) c = tolower(c);
    for (char& c : lowerPattern) c = tolower(c);
    
    return KMPSearch(lowerText, lowerPattern);
}

/**
 * Count occurrences of pattern in text
 */
int StringMatcher::countOccurrences(const string& text, const string& pattern) {
    return KMPSearch(text, pattern).size();
}

/**
 * Find first occurrence of pattern
 */
int StringMatcher::findFirst(const string& text, const string& pattern) {
    vector<int> positions = KMPSearch(text, pattern);
    return positions.empty() ? -1 : positions[0];
}
