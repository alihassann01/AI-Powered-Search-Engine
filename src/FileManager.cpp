#include "../header/FileManager.h"
#include <iostream>

// ==================== FileInfo Implementation ====================

FileInfo::FileInfo() : id(-1), wordCount(0), isLoaded(false) {}

// ==================== FileManager Implementation ====================

FileManager::FileManager() : nextFileId(0) {}

/**
 * Add a file to the manager
 * Time Complexity: O(n) where n is file size
 */
int FileManager::addFile(const string& filePath) {
    if (files.size() >= MAX_FILES) {
        cerr << "Error: Maximum file limit (" << MAX_FILES << ") reached." << endl;
        return -1;
    }

    // Check file extension - ONLY allow .txt and .docx files
    string ext = Utils::getFileExtension(filePath);
    if (ext != "txt" && ext != "docx") {
        cerr << "\n[ERROR] Only .txt and .docx files can be added!" << endl;
        cerr << "        You tried to add: " << Utils::getFileName(filePath) << endl;
        cerr << "        Supported formats: Text (.txt), Word (.docx)" << endl;
        return -1;
    }

    if (pathToId.find(filePath) != pathToId.end()) {
        cerr << "Warning: File already loaded: " << filePath << endl;
        return pathToId[filePath];
    }

    if (!Utils::fileExists(filePath)) {
        cerr << "Error: File not found: " << filePath << endl;
        return -1;
    }

    FileInfo info;
    info.id = nextFileId++;
    info.path = filePath;
    info.name = Utils::getFileName(filePath);
    info.content = Utils::readFile(filePath);
    info.lines = Utils::readFileLines(filePath);
    
    vector<string> words = Utils::tokenize(info.content);
    info.wordCount = words.size();
    info.isLoaded = true;

    int index = files.size();
    files.push_back(info);
    idToIndex[info.id] = index;
    pathToId[filePath] = info.id;

    return info.id;
}

/**
 * Add multiple files at once
 */
vector<int> FileManager::addFiles(const vector<string>& filePaths) {
    vector<int> ids;
    for (const string& path : filePaths) {
        ids.push_back(addFile(path));
    }
    return ids;
}

/**
 * Remove a file by ID
 * Time Complexity: O(1)
 */
bool FileManager::removeFile(int fileId) {
    auto it = idToIndex.find(fileId);
    if (it == idToIndex.end()) {
        cerr << "Error: File ID not found: " << fileId << endl;
        return false;
    }

    int index = it->second;
    FileInfo& info = files[index];
    
    pathToId.erase(info.path);
    
    info.isLoaded = false;
    info.content.clear();
    info.lines.clear();

    return true;
}

/**
 * Get file content by ID
 * Time Complexity: O(1)
 */
string FileManager::getContent(int fileId) {
    auto it = idToIndex.find(fileId);
    if (it != idToIndex.end() && files[it->second].isLoaded) {
        return files[it->second].content;
    }
    return "";
}

/**
 * Get file lines by ID
 * Time Complexity: O(1)
 */
vector<string> FileManager::getLines(int fileId) {
    auto it = idToIndex.find(fileId);
    if (it != idToIndex.end() && files[it->second].isLoaded) {
        return files[it->second].lines;
    }
    return {};
}

/**
 * Get file info by ID
 * Time Complexity: O(1)
 */
const FileInfo* FileManager::getFileInfo(int fileId) {
    auto it = idToIndex.find(fileId);
    if (it != idToIndex.end()) {
        return &files[it->second];
    }
    return nullptr;
}

/**
 * Get file name by ID
 */
string FileManager::getFileName(int fileId) {
    auto it = idToIndex.find(fileId);
    if (it != idToIndex.end()) {
        return files[it->second].name;
    }
    return "";
}

/**
 * Get file path by ID
 */
string FileManager::getFilePath(int fileId) {
    auto it = idToIndex.find(fileId);
    if (it != idToIndex.end()) {
        return files[it->second].path;
    }
    return "";
}

/**
 * Get word count for a file
 */
int FileManager::getWordCount(int fileId) {
    auto it = idToIndex.find(fileId);
    if (it != idToIndex.end()) {
        return files[it->second].wordCount;
    }
    return 0;
}

/**
 * Get count of loaded files
 */
int FileManager::getFileCount() {
    int count = 0;
    for (const FileInfo& info : files) {
        if (info.isLoaded) count++;
    }
    return count;
}

/**
 * Get maximum file limit
 */
int FileManager::getMaxFiles() const {
    return MAX_FILES;
}

/**
 * Get all loaded file IDs
 */
vector<int> FileManager::getAllFileIds() {
    vector<int> ids;
    for (const FileInfo& info : files) {
        if (info.isLoaded) {
            ids.push_back(info.id);
        }
    }
    return ids;
}

/**
 * Get all loaded files info
 */
vector<FileInfo> FileManager::getAllFiles() {
    vector<FileInfo> loadedFiles;
    for (const FileInfo& info : files) {
        if (info.isLoaded) {
            loadedFiles.push_back(info);
        }
    }
    return loadedFiles;
}

/**
 * Check if file is loaded
 */
bool FileManager::isFileLoaded(int fileId) {
    auto it = idToIndex.find(fileId);
    return it != idToIndex.end() && files[it->second].isLoaded;
}

/**
 * Clear all files
 */
void FileManager::clear() {
    files.clear();
    idToIndex.clear();
    pathToId.clear();
    nextFileId = 0;
}

/**
 * Get lines containing a pattern
 */
vector<pair<int, string>> FileManager::getLinesContaining(int fileId, const string& pattern) {
    vector<pair<int, string>> result;
    vector<string> lines = getLines(fileId);
    string lowerPattern = Utils::toLowerCase(pattern);
    
    for (int i = 0; i < lines.size(); i++) {
        string lowerLine = Utils::toLowerCase(lines[i]);
        if (lowerLine.find(lowerPattern) != string::npos) {
            result.push_back({i + 1, lines[i]});
        }
    }
    
    return result;
}
