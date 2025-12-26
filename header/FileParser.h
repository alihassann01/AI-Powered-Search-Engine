#ifndef FILE_PARSER_H
#define FILE_PARSER_H

#include <string>
#include <fstream>
#include <sstream>
#include <algorithm>
#include <cctype>
#include <cstdlib>
#include <cstdio>
#include <iostream>

using namespace std;

/**
 * FileParser - Extract clean text from .txt and .docx files
 * 
 * This parser only supports:
 * - .txt (plain text files)
 * - .docx (Microsoft Word documents)
 */
class FileParser {
public:
    /**
     * Parse a file and extract its text content
     * Only supports .txt and .docx files
     */
    static string parseFile(const string& filePath) {
        string ext = getExtension(filePath);
        
        // Text files - direct read
        if (ext == "txt") {
            return readFile(filePath);
        }
        
        // Word documents - PowerShell extraction
        if (ext == "docx") {
            return extractDocxWithPS(filePath);
        }
        
        // Unsupported format
        return "";
    }

private:
    /**
     * Get file extension in lowercase
     */
    static string getExtension(const string& path) {
        size_t dot = path.rfind('.');
        if (dot == string::npos) return "";
        string ext = path.substr(dot + 1);
        for (char& c : ext) c = tolower(c);
        return ext;
    }

    /**
     * Read plain text file
     */
    static string readFile(const string& path) {
        ifstream f(path);
        if (!f) return "";
        stringstream buf;
        buf << f.rdbuf();
        return buf.str();
    }

    /**
     * Extract DOCX using PowerShell with preserved line breaks
     */
    static string extractDocxWithPS(const string& filePath) {
        string tempFile = getTempFile();
        
        string psCmd = "powershell -NoProfile -ExecutionPolicy Bypass -Command \"";
        psCmd += "Add-Type -AssemblyName 'System.IO.Compression.FileSystem'; ";
        psCmd += "$zip = [System.IO.Compression.ZipFile]::OpenRead('" + escapePath(filePath) + "'); ";
        psCmd += "$entry = $zip.Entries | Where-Object { $_.FullName -eq 'word/document.xml' }; ";
        psCmd += "if ($entry) { ";
        psCmd += "$stream = $entry.Open(); ";
        psCmd += "$reader = New-Object System.IO.StreamReader($stream); ";
        psCmd += "$xml = $reader.ReadToEnd(); ";
        psCmd += "$reader.Close(); ";
        
        // Preserve paragraphs: Replace </w:p> and <w:br/> with newlines
        psCmd += "$xml = $xml -replace '</w:p>', [Environment]::NewLine; ";
        psCmd += "$xml = $xml -replace '<w:br/>', [Environment]::NewLine; ";
        psCmd += "$xml = $xml -replace '<w:cr/>', [Environment]::NewLine; ";
        
        // Remove remaining XML tags
        psCmd += "$text = $xml -replace '<[^>]+>', ' '; ";
        psCmd += "Write-Output $text; ";
        psCmd += "}; ";
        psCmd += "$zip.Dispose()\" > \"" + tempFile + "\" 2>nul";
        
        system(psCmd.c_str());
        
        string result = readFile(tempFile);
        remove(tempFile.c_str());
        
        if (result.length() < 20) {
            return "Failed to extract text from: " + filePath;
        }
        
        return cleanWordContent(result);
    }

    /**
     * Clean Word-specific artifacts (TOC, Field Codes)
     * Preserves newlines for proper sentence detection
     */
    static string cleanWordContent(const string& text) {
        string result = "";
        string word;
        
        for (size_t i = 0; i < text.length(); i++) {
            char c = text[i];
            
            if (isspace((unsigned char)c)) {
                if (!word.empty()) {
                    bool skip = false;
                    // Filter Word artifacts
                    if (word == "TOC" || word == "PAGEREF" || word == "SEQ" || 
                        word == "HYPERLINK" || word == "REF" || word == "ARABIC" || 
                        word == "MERGEFORMAT" || word.find("_Toc") == 0) {
                        skip = true;
                    }
                    else if (word.length() == 2 && word[0] == '\\') {
                        skip = true;
                    }
                    else if (!isValidWord(word)) {
                        skip = true;
                    }
                    
                    if (!skip) {
                        result += word;
                    }
                    word.clear();
                }
                
                // Preserve newlines
                if (c == '\n') result += '\n';
                else if (!result.empty() && result.back() != '\n' && result.back() != ' ') result += ' ';
            }
            else {
                word += c;
            }
        }
        
        // Process remaining word
        if (!word.empty() && isValidWord(word)) {
             result += word;
        }
        
        return cleanText(result);
    }

    /**
     * Check if a word is valid (not metadata or garbage)
     */
    static bool isValidWord(const string& word) {
        if (word.empty()) return false;
        
        bool hasDigit = false;
        bool hasAlpha = false;
        
        for (char c : word) {
            if (isdigit((unsigned char)c)) hasDigit = true;
            if (isalpha((unsigned char)c)) hasAlpha = true;
        }
        
        // Skip words that are just metadata numbers
        if (hasDigit && !hasAlpha && word.length() > 4) return false;
        if (hasDigit && !hasAlpha && word.length() == 1) return false;
        if (word.find("DOCPROPERTY") != string::npos) return false;
        
        return true;
    }

    /**
     * Escape single quotes for PowerShell path
     */
    static string escapePath(const string& path) {
        string result;
        for (char c : path) {
            if (c == '\'') result += "''";
            else result += c;
        }
        return result;
    }

    /**
     * Get temporary file path
     */
    static string getTempFile() {
        char* temp = getenv("TEMP");
        if (!temp) temp = getenv("TMP");
        string path = temp ? temp : ".";
        path += "\\se_temp_" + to_string(rand() % 100000) + ".txt";
        return path;
    }

    /**
     * Clean and normalize text output
     */
    static string cleanText(const string& text) {
        string result;
        bool lastWasSpace = false;
        
        for (char c : text) {
            if (c == '\r') continue;
            
            if (c == '\n') {
                if (!result.empty() && result.back() != '\n') {
                    result += '\n';
                    lastWasSpace = true;
                }
            }
            else if (c == ' ' || c == '\t') {
                if (!lastWasSpace && !result.empty() && result.back() != '\n') {
                    result += ' ';
                    lastWasSpace = true;
                }
            } 
            else if (isprint((unsigned char)c)) {
                result += c;
                lastWasSpace = false;
            }
        }
        
        // Trim whitespace
        size_t start = 0; 
        while (start < result.length() && isspace((unsigned char)result[start])) start++;
        
        size_t end = result.length();
        while (end > start && isspace((unsigned char)result[end-1])) end--;
        
        if (start < end) return result.substr(start, end - start);
        return "";
    }
};

#endif // FILE_PARSER_H
