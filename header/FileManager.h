#ifndef FILE_MANAGER_H
#define FILE_MANAGER_H

#include <string>
#include <vector>
#include <unordered_map>
#include "Utils.h"

using namespace std;

/**
 * FileInfo - Metadata about a loaded file
 */
struct FileInfo {
    int id;
    string path;
    string name;
    string content;
    vector<string> lines;
    int wordCount;
    bool isLoaded;

    FileInfo();
};

/**
 * FileManager - Manages file loading, storage, and retrieval
 * 
 * DSA Concepts:
 * 1. Hash Map (unordered_map) - O(1) file lookup by ID
 * 2. Vector - Dynamic array for file list management
 * 
 * Constraints: Maximum 300 files
 */
class FileManager {
private:
    static const int MAX_FILES = 300;
    
    vector<FileInfo> files;
    unordered_map<int, int> idToIndex;
    unordered_map<string, int> pathToId;
    int nextFileId;

public:
    FileManager();

    int addFile(const string& filePath);
    vector<int> addFiles(const vector<string>& filePaths);
    bool removeFile(int fileId);
    string getContent(int fileId);
    vector<string> getLines(int fileId);
    const FileInfo* getFileInfo(int fileId);
    string getFileName(int fileId);
    string getFilePath(int fileId);
    int getWordCount(int fileId);
    int getFileCount();
    int getMaxFiles() const;
    vector<int> getAllFileIds();
    vector<FileInfo> getAllFiles();
    bool isFileLoaded(int fileId);
    void clear();
    vector<pair<int, string>> getLinesContaining(int fileId, const string& pattern);
};

#endif // FILE_MANAGER_H
