#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QMessageBox>
#include <QStringList>
#include <QCheckBox>
#include <QFileInfo>
MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    // --- SETUP TABLE COLUMNS ---
    ui->fileTable->setColumnCount(5); // Checkbox, ID, Name, Type, Words
    QStringList headers;
    headers << "Select" << "ID" << "File Name" << "Type" << "Word Count";
    ui->fileTable->setHorizontalHeaderLabels(headers);

    // Make columns stretch to look good
    ui->fileTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    // Make the checkbox column small
    ui->fileTable->horizontalHeader()->setSectionResizeMode(0, QHeaderView::ResizeToContents);

    // Populate the "Search Scope" Combo Box
    ui->scopeCombo->clear();
    ui->scopeCombo->addItem("Search ALL Files");
    ui->scopeCombo->addItem("Search Selected Files Only");

    // --- NEW: SETUP AUTOCOMPLETE ---
    myModel = new QStringListModel(this);
    myCompleter = new QCompleter(myModel, this);
    myCompleter->setCaseSensitivity(Qt::CaseInsensitive);
    ui->searchInput->setCompleter(myCompleter);

    // --- FIX 1: CONNECT ENTER KEY TO BUTTONS ---
    // When Enter is pressed in pathInput -> Click addPathBtn
    connect(ui->pathInput, &QLineEdit::returnPressed, ui->addPathBtn, &QPushButton::click);

    // When Enter is pressed in searchInput -> Click searchBtn
    connect(ui->searchInput, &QLineEdit::returnPressed, ui->searchBtn, &QPushButton::click);

    // When Enter is pressed in relatedInput -> Click relatedBtn
    connect(ui->relatedInput, &QLineEdit::returnPressed, ui->relatedBtn, &QPushButton::click);

    // When Enter is pressed in simInput -> Click simBtn
    connect(ui->simInput, &QLineEdit::returnPressed, ui->simBtn, &QPushButton::click);

}

MainWindow::~MainWindow()
{
    delete ui;
}

// =========================================================
// TAB 1: FILE MANAGER LOGIC
// =========================================================

// 1. Logic for "Confirm & Add" (Paste Bar)
#include <QFileInfo> // Make sure this is at the top

void MainWindow::on_addPathBtn_clicked()
{
    QString rawText = ui->pathInput->text();

    if(rawText.trimmed().isEmpty()) {
        QMessageBox::warning(this, "Empty Input", "Please paste file paths separated by semicolons (;).");
        return;
    }

    QStringList paths = rawText.split(';', Qt::SkipEmptyParts);
    int addedCount = 0;
    QString errorMessages = "";

    // 1. Get list of currently loaded files to check for duplicates
    std::vector<FileInfo> existingFiles = myEngine.getAllFiles();

    for(QString path : paths) {
        QString qCleanPath = path.trimmed();
        qCleanPath.replace("\"", ""); // Remove quotes

        QFileInfo fileInfo(qCleanPath);
        std::string cleanPath = qCleanPath.toStdString();

        // --- ERROR CHECK 1: File Existence ---
        if(!fileInfo.exists()) {
            errorMessages += "• File not found: " + fileInfo.fileName() + "\n";
            continue;
        }

        // --- ERROR CHECK 2: File Extension ---
        QString ext = fileInfo.suffix().toLower();
        if(ext != "txt" && ext != "docx") {
            errorMessages += "• Invalid format: " + fileInfo.fileName() + " (Only .txt and .docx allowed)\n";
            continue;
        }

        // --- ERROR CHECK 3: Duplicate Check (NEW!) ---
        bool isDuplicate = false;
        for(const auto& file : existingFiles) {
            // Compare paths (handling forward/backward slashes differences)
            QString existingPath = QString::fromStdString(file.path);
            if(QFileInfo(existingPath) == fileInfo) {
                isDuplicate = true;
                break;
            }
        }

        if(isDuplicate) {
            errorMessages += "• Already loaded: " + fileInfo.fileName() + "\n";
            continue;
        }

        // --- ADD FILE ---
        if(myEngine.addFile(cleanPath) != -1) {
            addedCount++;
            // Refresh our local list so if user adds the same file twice in one paste, it catches the second one
            existingFiles = myEngine.getAllFiles();
        } else {
            errorMessages += "• Engine error: " + fileInfo.fileName() + "\n";
        }
    }

    if(addedCount > 0) {
        updateFileTable();
        updateStats();
        ui->pathInput->clear();
        QString msg = QString("Successfully added %1 files.").arg(addedCount);
        if(!errorMessages.isEmpty()) msg += "\n\nWarnings:\n" + errorMessages;
        QMessageBox::information(this, "Result", msg);
    } else {
        if(!errorMessages.isEmpty()) {
            QMessageBox::warning(this, "Add Failed", "Could not add files:\n\n" + errorMessages);
        }
    }
}

// 2. Logic to Refresh the Table Widget
void MainWindow::updateFileTable()
{
    ui->fileTable->setRowCount(0); // Clear old rows
    std::vector<FileInfo> files = myEngine.getAllFiles();

    for(const auto& file : files) {
        int row = ui->fileTable->rowCount();
        ui->fileTable->insertRow(row);

        // Column 0: Checkbox for selection
        QTableWidgetItem *checkItem = new QTableWidgetItem();
        checkItem->setCheckState(Qt::Unchecked);
        ui->fileTable->setItem(row, 0, checkItem);

        // Column 1: ID
        ui->fileTable->setItem(row, 1, new QTableWidgetItem(QString::number(file.id)));

        // Column 2: Name
        ui->fileTable->setItem(row, 2, new QTableWidgetItem(QString::fromStdString(file.name)));

        // Column 3: Type
        QString type = (file.name.find(".docx") != std::string::npos) ? "DOCX" : "TXT";
        ui->fileTable->setItem(row, 3, new QTableWidgetItem(type));

        // Column 4: Word Count
        ui->fileTable->setItem(row, 4, new QTableWidgetItem(QString::number(file.wordCount)));
    }
}

// 3. Logic for "Remove Selected"
void MainWindow::on_removeBtn_clicked()
{
    std::vector<int> idsToRemove;

    // Check which boxes are ticked
    for(int i = 0; i < ui->fileTable->rowCount(); ++i) {
        if(ui->fileTable->item(i, 0)->checkState() == Qt::Checked) {
            int id = ui->fileTable->item(i, 1)->text().toInt();
            idsToRemove.push_back(id);
        }
    }

    if(idsToRemove.empty()) {
        QMessageBox::information(this, "Info", "No files selected. Tick the checkboxes first.");
        return;
    }

    // --- CONFIRMATION DIALOG ---
    QMessageBox::StandardButton reply;
    reply = QMessageBox::question(this, "Confirm Deletion",
                                  QString("Are you sure you want to remove %1 selected file(s)?").arg(idsToRemove.size()),
                                  QMessageBox::Yes|QMessageBox::No);

    if (reply == QMessageBox::No) {
        return; // Stop if user clicks No
    }

    // Proceed to remove
    for(int id : idsToRemove) {
        myEngine.removeFile(id);
    }

    updateFileTable();
    updateStats();
    QMessageBox::information(this, "Removed", QString("Removed %1 files.").arg(idsToRemove.size()));
}


void MainWindow::on_clearBtn_clicked()
{
    if(myEngine.getFileCount() == 0) {
        QMessageBox::information(this, "Info", "The list is already empty.");
        return;
    }

    // --- CONFIRMATION DIALOG ---
    QMessageBox::StandardButton reply;
    reply = QMessageBox::question(this, "Confirm Clear",
                                  "Are you sure you want to delete ALL files from the engine?\nThis cannot be undone.",
                                  QMessageBox::Yes|QMessageBox::No);

    if (reply == QMessageBox::No) {
        return; // Stop if user clicks No
    }

    myEngine.clear();
    updateFileTable();
    updateStats();
    QMessageBox::information(this, "Success", "All files have been cleared.");
}
// Handle row selection (Optional: selecting row also checks the box)
void MainWindow::on_fileTable_cellClicked(int row, int column)
{
    // Auto-check the box if user clicks anywhere on the row
    QTableWidgetItem *item = ui->fileTable->item(row, 0);
    if(item->checkState() == Qt::Unchecked) item->setCheckState(Qt::Checked);
    else item->setCheckState(Qt::Unchecked);
}


// =========================================================
// TAB 2: SEARCH & AI LOGIC
// =========================================================

void MainWindow::on_searchBtn_clicked()
{
    QString qQuery = ui->searchInput->text();
    std::string query = qQuery.toStdString();

    ui->resultList->clear();
    ui->aiOutputBox->clear(); // Clear separate AI box

    if(query.empty()) {
        QMessageBox::warning(this, "Warning", "Please enter text to search.");
        return;
    }

    // --- HANDLE SCOPE (Select Files vs All) ---
    // Check what the user selected in the Combo Box
    if(ui->scopeCombo->currentIndex() == 1) {
        // Index 1 = "Search Selected Files Only"
        // We need to tell the engine WHICH files are selected in the GUI
        myEngine.clearSelection(); // Reset engine selection

        bool anySelected = false;
        for(int i = 0; i < ui->fileTable->rowCount(); ++i) {
            if(ui->fileTable->item(i, 0)->checkState() == Qt::Checked) {
                int id = ui->fileTable->item(i, 1)->text().toInt();
                myEngine.selectFile(id);
                anySelected = true;
            }
        }

        if(!anySelected) {
            QMessageBox::warning(this, "Scope Error", "You chose 'Search Selected' but no files are checked in the File Manager tab.");
            return;
        }
    } else {
        // Index 0 = "Search All"
        myEngine.selectAllFiles();
    }

    // --- PERFORM SEARCH ---
    std::vector<SearchResult> results = myEngine.search(query);

    if (results.empty()) {
        ui->resultList->addItem("No results found.");
        return;
    }

    // Display Results in List Widget
    for(const auto& result : results) {
        QString header = QString("FILE: %1 | Score: %2 | Matches: %3")
        .arg(QString::fromStdString(result.fileName))
            .arg(result.relevanceScore, 0, 'f', 2)
            .arg(result.matchCount);

        ui->resultList->addItem(header);

        for(const auto& line : result.matchedLines) {
            ui->resultList->addItem("   Line " + QString::number(line.first) + ": " + QString::fromStdString(line.second));
        }
        ui->resultList->addItem("___________________________________________________");
    }

    // --- HANDLE AI ANALYSIS ---
    // Check if the Checkbox is ticked
    if(ui->aiCheckBox->isChecked()) {
        ui->aiOutputBox->setText("Connecting to server... Please wait...");
        QApplication::processEvents(); // Prevent freezing

        if(!myEngine.isAIAvailable()) {
            ui->aiOutputBox->setText("Error: Ollama is not running. Please run 'ollama serve' in your terminal.");
        } else {
            std::string summary = myEngine.analyzeWithAI(query, results);
            ui->aiOutputBox->setText(QString::fromStdString(summary));
        }
    }
}


// =========================================================
// TAB 3: STATISTICS & GRAPH LOGIC
// =========================================================

void MainWindow::on_refreshStatsBtn_clicked()
{
    updateStats();
}

void MainWindow::updateStats()
{
    // Capture the console output buffer or use specific getters if you added them
    // Since your console code printed stats, let's look at what we can get:

    ui->lblTotalFiles->setText("Files Loaded: " + QString::number(myEngine.getFileCount()));

    // Calculate total words by summing up files
    long totalWords = 0;
    std::vector<FileInfo> files = myEngine.getAllFiles();
    for(const auto& f : files) totalWords += f.wordCount;
    ui->lblTotalWords->setText("Total Words: " + QString::number(totalWords));

    ui->lblNodes->setText("Graph Nodes: " + QString::number(myEngine.getGraphNodeCount()));
    ui->lblEdges->setText("Graph Edges: " + QString::number(myEngine.getGraphEdgeCount()));
}

void MainWindow::on_relatedBtn_clicked()
{
    QString word = ui->relatedInput->text();
    ui->graphOutput->clear();

    if(word.isEmpty()) return;

    std::vector<std::string> related = myEngine.findRelatedWords(word.toStdString(), 15);

    if(related.empty()) ui->graphOutput->addItem("No related words found.");

    for(const auto& w : related) {
        ui->graphOutput->addItem(QString::fromStdString(w));
    }
}

void MainWindow::on_simBtn_clicked()
{
    bool ok;
    int id = ui->simInput->text().toInt(&ok);
    ui->graphOutput->clear();

    if(!ok) {
        ui->graphOutput->addItem("Invalid ID.");
        return;
    }

    auto similar = myEngine.findSimilarDocuments(id, 5);
    if(similar.empty()) ui->graphOutput->addItem("No similar documents.");

    for(const auto& p : similar) {
        ui->graphOutput->addItem("File ID " + QString::number(p.first) + " Similarity: " + QString::number(p.second * 100) + "%");
    }
}


// This function runs every time you type a character in the search bar
void MainWindow::on_searchInput_textEdited(const QString &arg1)
{
    // 1. Don't search if only 1 letter (too many results)
    if(arg1.length() < 2) return;

    // 2. ASK THE TRIE for suggestions
    // This calls your backend: trie.autocomplete(prefix)
    std::vector<std::string> suggestions = myEngine.autocomplete(arg1.toStdString());

    // 3. Convert C++ vector to Qt String List
    QStringList qSuggestions;
    for(const auto& word : suggestions) {
        qSuggestions << QString::fromStdString(word);
    }

    // 4. Update the dropdown list
    myModel->setStringList(qSuggestions);
}
