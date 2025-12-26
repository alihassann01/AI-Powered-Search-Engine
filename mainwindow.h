#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QTableWidgetItem>
#include <QCompleter>
#include <QStringListModel>
#include "header/SearchEngine.h"

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    // --- Tab 1: File Manager Slots ---
    void on_addPathBtn_clicked();   // Logic for "Confirm & Add" paste bar
    void on_removeBtn_clicked();    // Logic for "Remove Selected"
    void on_clearBtn_clicked();     // Logic for "Clear All"
    void on_fileTable_cellClicked(int row, int column); // Logic for selecting rows

    // --- Tab 2: Search Slots ---
    void on_searchBtn_clicked();    // Logic for Search + AI

    // --- Tab 3: Stats & Graph Slots ---
    void on_refreshStatsBtn_clicked(); // Logic to show stats
    void on_relatedBtn_clicked();      // BFS Logic
    void on_simBtn_clicked();

    // --- NEW SLOT: Detects when you type ---
    void on_searchInput_textEdited(const QString &arg1);

private:
    Ui::MainWindow *ui;
    SearchEngine myEngine; // Your existing backend

    // --- NEW VARIABLES ---
    QCompleter *myCompleter;      // The dropdown object
    QStringListModel *myModel;    // The list of words inside it

    // Helper functions
    void updateFileTable(); // Refreshes the list of files
    void updateStats();     // Updates the labels in Tab 3
};
#endif // MAINWINDOW_H
