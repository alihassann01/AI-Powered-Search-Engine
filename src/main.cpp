/**
 * +==============================================================================+
 * |                     AI-POWERED SEARCH ENGINE - DSA PROJECT                   |
 * +==============================================================================+
 * |  A powerful file search engine implementing various DSA concepts:            |
 * |  - Trie (Prefix Tree) - Fast word/prefix searching                           |
 * |  - Inverted Index - Word to document mapping                                 |
 * |  - KMP Algorithm - Efficient pattern matching                                |
 * |  - Rabin-Karp Algorithm - Hash-based pattern matching                        |
 * |  - TF-IDF Ranking - Relevance scoring like Google                            |
 * |  - Max Heap - Efficient result sorting                                       |
 * |  - Hash Maps - O(1) lookups throughout                                       |
 * |  - Graph + BFS - Related words discovery                                     |
 * |  - AI Integration - TinyLlama via Ollama for analysis                        |
 * +==============================================================================+
 * 
 * Supported File Formats: .txt (Text) and .docx (Word) ONLY
 * 
 * Features:
 * - Add up to 300 files for searching
 * - Search words, phrases, or sentences
 * - Results ranked by relevance (TF-IDF)
 * - Full sentence display in search results
 * - AI-powered analysis of search results
 * - Find related words using Graph BFS
 * - Find similar documents using Jaccard similarity
 */

#include <iostream>
#include <string>
#include <vector>
#include <limits>
#include <iomanip>
#include <sstream>
#include "../header/SearchEngine.h"

using namespace std;

// ==================== UI Helper Functions ====================

void printLine(int width = 68) {
    cout << "+";
    for (int i = 0; i < width; i++) cout << "=";
    cout << "+\n";
}

void printDashLine(int width = 68) {
    cout << "+";
    for (int i = 0; i < width; i++) cout << "-";
    cout << "+\n";
}

void printHeader() {
    cout << "\n";
    printLine();
    cout << "|                AI-POWERED SEARCH ENGINE                  |\n";
    printLine();
}

void printMenu(SearchEngine& engine) {
    cout << "\n";
    printLine();
    cout << "|  Files: " << setw(3) << engine.getFileCount() << "/" << engine.getMaxFiles() 
         << "                  Selected: " << setw(3) << engine.getSelectedCount() << " files";
    cout << "        |\n";
    printDashLine();
    cout << "|  [1] Add File(s)                                                 |\n";
    cout << "|  [2] Remove File(s)                                              |\n";
    cout << "|  [3] List Files                                                  |\n";
    cout << "|  [4] Select Files for Search                                     |\n";
    cout << "|  [5] Search                                                      |\n";
    cout << "|  [6] Show Statistics                                             |\n";
    cout << "|  [7] Clear All Files                                             |\n";
    printDashLine();
    cout << "|  [8] Find Related Words                                          |\n";
    cout << "|  [9] Find Similar Files                                          |\n";
    printDashLine();
    cout << "|  [0] Exit                                                        |\n";
    printLine();
    cout << "\nEnter choice: ";
}

void printDivider() {
    cout << "----------------------------------------------------------------------\n";
}

void waitForEnter() {
    cout << "\nPress Enter to continue...";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cin.get();
}

void clearInputBuffer() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

// ==================== Feature Functions ====================

/**
 * Add file(s) to the search engine
 */
void addFiles(SearchEngine& engine) {
    Utils::clearScreen();
    cout << "\n";
    printLine(52);
    cout << "|                    ADD FILE(S)                     |\n";
    printDashLine(52);
    cout << "|  Supported formats: .txt and .docx ONLY            |\n";
    printDashLine(52);
    cout << "|  Enter file path(s) to add.                        |\n";
    cout << "|  For multiple files, separate with semicolon (;)   |\n";
    cout << "|  Type 'done' when finished.                        |\n";
    printLine(52);
    cout << "\n";
    
    clearInputBuffer();
    
    while (true) {
        cout << "File path (or 'done'): ";
        string input;
        getline(cin, input);
        
        if (Utils::toLowerCase(input) == "done") break;
        if (input.empty()) continue;
        
        // Check if multiple paths separated by semicolon
        stringstream ss(input);
        string path;
        while (getline(ss, path, ';')) {
            path = Utils::trim(path);
            if (!path.empty()) {
                engine.addFile(path);
            }
        }
    }
}

/**
 * Remove file(s) from the search engine
 */
void removeFile(SearchEngine& engine) {
    if (engine.getFileCount() == 0) {
        cout << "\nNo files loaded.\n";
        return;
    }
    
    // List files first
    cout << "\n=================== LOADED FILES ===================\n";
    vector<FileInfo> files = engine.getAllFiles();
    for (const FileInfo& file : files) {
        cout << "  [" << file.id << "] " << file.name << endl;
    }
    cout << "=====================================================\n";
    
    cout << "\nEnter file ID(s) to remove (comma separated, e.g., 0,1,3)\n";
    cout << "Or type 'cancel' to go back: ";
    
    clearInputBuffer();
    string input;
    getline(cin, input);
    
    if (Utils::toLowerCase(input) == "cancel" || input.empty()) {
        cout << "\nCancelled.\n";
        return;
    }
    
    // Parse comma-separated IDs
    stringstream ss(input);
    string idStr;
    int removedCount = 0;
    
    while (getline(ss, idStr, ',')) {
        try {
            int id = stoi(Utils::trim(idStr));
            if (engine.removeFile(id)) {
                removedCount++;
            }
        } catch (...) {
            cout << "Invalid ID: " << idStr << endl;
        }
    }
    
    cout << "\nRemoved " << removedCount << " file(s).\n";
}

/**
 * List all loaded files
 */
void listFiles(SearchEngine& engine) {
    Utils::clearScreen();
    vector<FileInfo> files = engine.getAllFiles();
    
    cout << "\n";
    printLine(72);
    cout << "|                          LOADED FILES                                  |\n";
    printDashLine(72);
    
    if (files.empty()) {
        cout << "|  No files loaded yet.                                                  |\n";
    } else {
        cout << "|  ID   | Type       | Words   | Name                                   |\n";
        printDashLine(72);
        
        for (const FileInfo& file : files) {
            string fileType = Utils::getFileTypeDescription(file.path);
            cout << "|  " << setw(4) << left << file.id << " | " 
                 << setw(10) << left << fileType << " | "
                 << setw(7) << file.wordCount << " | " 
                 << setw(38) << left << file.name.substr(0, 38) << "|\n";
        }
    }
    printLine(72);
    
    cout << "\nTotal files: " << engine.getFileCount() << "/" << engine.getMaxFiles() << endl;
    cout << "Supported formats: .txt (Text) and .docx (Word) ONLY\n";
    
    waitForEnter();
}

/**
 * Select files for searching
 */
void selectFiles(SearchEngine& engine) {
    if (engine.getFileCount() == 0) {
        cout << "\nNo files loaded.\n";
        return;
    }
    
    Utils::clearScreen();
    cout << "\n";
    printLine(54);
    cout << "|                   FILE SELECTION                       |\n";
    printDashLine(54);
    cout << "|  [1] Search ALL files                                  |\n";
    cout << "|  [2] Select specific files                             |\n";
    cout << "|  [3] Clear selection (search all)                      |\n";
    printLine(54);
    cout << "\nEnter choice: ";
    
    int choice;
    cin >> choice;
    
    switch (choice) {
        case 1:
            engine.selectAllFiles();
            cout << "\nAll files selected for search.\n";
            break;
            
        case 2: {
            // Show files
            vector<FileInfo> files = engine.getAllFiles();
            cout << "\nAvailable files:\n";
            printDivider();
            for (const FileInfo& file : files) {
                cout << "  [" << file.id << "] " << file.name << endl;
            }
            printDivider();
            
            engine.clearSelection();
            
            cout << "\nEnter file IDs to select (comma separated, e.g., 0,1,3): ";
            clearInputBuffer();
            string input;
            getline(cin, input);
            
            stringstream ss(input);
            string idStr;
            while (getline(ss, idStr, ',')) {
                try {
                    int id = stoi(Utils::trim(idStr));
                    engine.selectFile(id);
                    cout << "Selected file ID: " << id << endl;
                } catch (...) {
                    cout << "Invalid ID: " << idStr << endl;
                }
            }
            break;
        }
            
        case 3:
            engine.clearSelection();
            cout << "\nSelection cleared. Will search all files.\n";
            break;
            
        default:
            cout << "\nInvalid choice.\n";
    }
}

/**
 * Perform search
 */
void performSearch(SearchEngine& engine) {
    if (engine.getFileCount() == 0) {
        cout << "\nNo files loaded. Please add files first.\n";
        return;
    }
    
    Utils::clearScreen();
    cout << "\n";
    printLine(56);
    cout << "|                        SEARCH                          |\n";
    printDashLine(56);
    cout << "|  Enter a word, phrase, or sentence to search.          |\n";
    cout << "|  Searching in: " << setw(39) << left 
         << (engine.getSelectedCount() == engine.getFileCount() ? 
             "ALL files" : to_string(engine.getSelectedCount()) + " selected files") << "|\n";
    printLine(56);
    
    clearInputBuffer();
    cout << "\nSearch query: ";
    string query;
    getline(cin, query);
    
    if (query.empty()) {
        cout << "Empty query.\n";
        return;
    }
    
    // Show autocomplete suggestions
    vector<string> suggestions = engine.autocomplete(query);
    if (!suggestions.empty() && query.length() >= 2) {
        cout << "\nDid you mean: ";
        for (int i = 0; i < min(5, (int)suggestions.size()); i++) {
            cout << suggestions[i];
            if (i < min(4, (int)suggestions.size() - 1)) cout << ", ";
        }
        cout << "?\n";
    }
    
    // Perform search
    cout << "\nSearching...\n";
    vector<SearchResult> results = engine.search(query);
    
    // Display results
    cout << "\n";
    printLine(68);
    cout << "|                      SEARCH RESULTS                              |\n";
    printDashLine(68);
    cout << "|  Query: \"" << setw(55) << left << query.substr(0, 55) << "\" |\n";
    cout << "|  Found in: " << setw(4) << results.size() << " file(s)                                          |\n";
    printDashLine(68);
    
    if (results.empty()) {
        cout << "|  No results found.                                                |\n";
    } else {
        int rank = 1;
        for (const SearchResult& result : results) {
            printDashLine(68);
            cout << "|  #" << rank << " [Relevance: " << fixed << setprecision(3) << result.relevanceScore 
                 << "]  " << setw(44) << left << result.fileName.substr(0, 44) << "|\n";
            cout << "|  Matches: " << setw(5) << result.matchCount 
                 << "  |  Total Words: " << setw(6) << result.totalWords << "                      |\n";
            
            // Show ALL matched lines with FULL sentences containing the query
            for (const auto& line : result.matchedLines) {
                cout << "|    Line " << setw(4) << line.first << ": " << line.second << endl;
            }
            
            rank++;
            if (rank > 10) {
                cout << "|  ... and " << (results.size() - 10) << " more results                                       |\n";
                break;
            }
        }
    }
    
    printLine(68);
    
    // AI Analysis option (only if results exist)
    if (!results.empty()) {
        cout << "\n";
        printLine(56);
        cout << "|          AI ANALYSIS (Powered by TinyLlama)            |\n";
        printDashLine(56);
        cout << "|  [1] Analyze results with AI                           |\n";
        cout << "|  [2] Skip and continue                                 |\n";
        printLine(56);
        cout << "\nChoice: ";
        
        int aiChoice;
        cin >> aiChoice;
        
        if (aiChoice == 1) {
            cout << "\nConnecting to AI...";
            
            if (!engine.isAIAvailable()) {
                cout << "\n\n";
                printLine(68);
                cout << "|                      AI NOT AVAILABLE                             |\n";
                printDashLine(68);
                cout << "|  Ollama server is not running.                                    |\n";
                cout << "|  Start Ollama with: ollama serve                                  |\n";
                cout << "|  Or run: ollama run tinyllama                                     |\n";
                printLine(68);
            } else {
                cout << " Generating summary...\n";
                cout << "(This may take a moment)\n\n";
                
                string aiSummary = engine.analyzeWithAI(query, results);
                
                printLine(68);
                cout << "|                      AI ANALYSIS                                  |\n";
                printDashLine(68);
                cout << "|  Query: \"" << setw(55) << left << query.substr(0, 55) << "\" |\n";
                printDashLine(68);
                
                // Word wrap the AI summary for display
                string line;
                stringstream ss(aiSummary);
                while (getline(ss, line)) {
                    // Split long lines
                    while (line.length() > 64) {
                        cout << "|  " << setw(64) << left << line.substr(0, 64) << "  |\n";
                        line = line.substr(64);
                    }
                    if (!line.empty()) {
                        cout << "|  " << setw(64) << left << line << "  |\n";
                    }
                }
                
                printLine(68);
            }
        }
    }
    
    waitForEnter();
}

/**
 * Show statistics
 */
void showStats(SearchEngine& engine) {
    Utils::clearScreen();
    engine.printStats();
    waitForEnter();
}

/**
 * Clear all files
 */
void clearAllFiles(SearchEngine& engine) {
    if (engine.getFileCount() == 0) {
        cout << "\nNo files to clear.\n";
        return;
    }
    
    cout << "\nAre you sure you want to remove all " << engine.getFileCount() << " files? (y/n): ";
    char confirm;
    cin >> confirm;
    
    if (confirm == 'y' || confirm == 'Y') {
        engine.clear();
    } else {
        cout << "\nCancelled.\n";
    }
}

/**
 * Find related words using Graph BFS
 */
void findRelatedWordsUI(SearchEngine& engine) {
    if (engine.getFileCount() == 0) {
        cout << "\nNo files loaded. Please add files first.\n";
        waitForEnter();
        return;
    }
    
    Utils::clearScreen();
    cout << "\n";
    printLine(56);
    cout << "|              FIND RELATED WORDS               |\n";
    printDashLine(56);
    cout << "|  Enter a word to find related words that commonly       |\n";
    cout << "|  appear together in your documents.                     |\n";
    printLine(56);
    
    clearInputBuffer();
    cout << "\nEnter word: ";
    string word;
    getline(cin, word);
    
    if (word.empty()) {
        cout << "Empty input.\n";
        return;
    }
    
    cout << "\nSearching for words related to \"" << word << "\"...\n";
    vector<string> related = engine.findRelatedWords(word, 15);
    
    cout << "\n";
    printLine(56);
    cout << "|                    RELATED WORDS                        |\n";
    printDashLine(56);
    
    if (related.empty()) {
        cout << "|  No related words found.                                |\n";
        cout << "|  (Try adding more files or search for a different word) |\n";
    } else {
        cout << "|  Found " << related.size() << " words related to \"" << word << "\":\n";
        printDashLine(56);
        for (int i = 0; i < related.size(); i++) {
            cout << "|    " << (i + 1) << ". " << setw(48) << left << related[i] << "|\n";
        }
    }
    
    printLine(56);
    waitForEnter();
}

/**
 * Find similar files using Graph Jaccard Similarity
 */
void findSimilarFilesUI(SearchEngine& engine) {
    if (engine.getFileCount() < 2) {
        cout << "\nNeed at least 2 files to compare. Please add more files.\n";
        waitForEnter();
        return;
    }
    
    Utils::clearScreen();
    cout << "\n";
    printLine(58);
    cout << "|          FIND SIMILAR FILES               |\n";
    printDashLine(58);
    
    // List files
    vector<FileInfo> files = engine.getAllFiles();
    cout << "|  Available files:                                          |\n";
    printDashLine(58);
    for (const FileInfo& file : files) {
        cout << "|    [" << file.id << "] " << setw(50) << left << file.name.substr(0, 50) << "|\n";
    }
    printLine(58);
    
    cout << "\nEnter file ID to find similar files: ";
    int fileId;
    cin >> fileId;
    
    cout << "\nFinding files similar to ID " << fileId << "...\n";
    vector<pair<int, double>> similar = engine.findSimilarDocuments(fileId, 5);
    
    cout << "\n";
    printLine(58);
    cout << "|                    SIMILAR FILES                           |\n";
    printDashLine(58);
    
    if (similar.empty()) {
        cout << "|  No similar files found.                                   |\n";
    } else {
        cout << "|  File                                        Similarity    |\n";
        printDashLine(58);
        for (const auto& pair : similar) {
            const FileInfo* info = nullptr;
            for (const FileInfo& f : files) {
                if (f.id == pair.first) {
                    info = &f;
                    break;
                }
            }
            if (info) {
                cout << "|  [" << pair.first << "] " << setw(40) << left << info->name.substr(0, 40)
                     << fixed << setprecision(1) << (pair.second * 100) << "%      |\n";
            }
        }
    }
    
    printLine(58);
    waitForEnter();
}

// ==================== Main Function ====================

int main() {
    SearchEngine engine;
    
    Utils::clearScreen();
    printHeader();
    
    cout << "\n  Welcome to the AI-Powered Search Engine!\n";
    cout << "  This is a DSA project demonstrating:\n";
    cout << "    - Trie for prefix searching\n";
    cout << "    - Inverted Index for word-to-file mapping\n";
    cout << "    - KMP/Rabin-Karp for pattern matching\n";
    cout << "    - TF-IDF for relevance ranking\n";
    cout << "    - Max Heap for result sorting\n";
    cout << "    - Graph + BFS for related words\n";
    cout << "    - Jaccard Similarity for document matching\n";
    
    waitForEnter();
    
    int choice;
    do {
        Utils::clearScreen();
        printHeader();
        printMenu(engine);
        
        // Handle invalid input (letters instead of numbers)
        if (!(cin >> choice)) {
            cin.clear();  // Clear error state
            cin.ignore(numeric_limits<streamsize>::max(), '\n');  // Discard invalid input
            cout << "\n[ERROR] Invalid input! Please enter a number (0-7).\n";
            cout << "Press Enter to continue...";
            cin.get();
            continue;
        }
        
        switch (choice) {
            case 1:
                addFiles(engine);
                break;
            case 2:
                removeFile(engine);
                break;
            case 3:
                listFiles(engine);
                break;
            case 4:
                selectFiles(engine);
                break;
            case 5:
                performSearch(engine);
                break;
            case 6:
                showStats(engine);
                break;
            case 7:
                clearAllFiles(engine);
                break;
            case 8:
                findRelatedWordsUI(engine);
                break;
            case 9:
                findSimilarFilesUI(engine);
                break;
            case 0:
                cout << "\nThank you for using the AI-Powered Search Engine!\n";
                cout << "Goodbye!\n";
                break;
            default:
                cout << "\n[ERROR] Invalid choice! Please enter a number between 0 and 9.\n";
                cout << "Press Enter to continue...";
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cin.get();
        }
        
    } while (choice != 0);
    
    return 0;
}
