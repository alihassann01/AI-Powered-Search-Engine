/********************************************************************************
** Form generated from reading UI file 'mainwindow.ui'
**
** Created by: Qt User Interface Compiler version 6.10.1
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_MAINWINDOW_H
#define UI_MAINWINDOW_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QCheckBox>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QGroupBox>
#include <QtWidgets/QHeaderView>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QListWidget>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QMenuBar>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QStatusBar>
#include <QtWidgets/QTabWidget>
#include <QtWidgets/QTableWidget>
#include <QtWidgets/QTextBrowser>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_MainWindow
{
public:
    QWidget *centralwidget;
    QTabWidget *tabWidget;
    QWidget *tab_2;
    QTableWidget *fileTable;
    QPushButton *addPathBtn;
    QPushButton *removeBtn;
    QPushButton *clearBtn;
    QLabel *label;
    QLineEdit *pathInput;
    QWidget *tab;
    QLineEdit *searchInput;
    QPushButton *searchBtn;
    QCheckBox *aiCheckBox;
    QListWidget *resultList;
    QComboBox *scopeCombo;
    QLabel *resultList_2;
    QTextBrowser *aiOutputBox;
    QWidget *tab_3;
    QGroupBox *groupBox;
    QLabel *lblTotalFiles;
    QLabel *lblTotalWords;
    QLabel *lblNodes;
    QLabel *lblEdges;
    QPushButton *refereshStatsBtn;
    QGroupBox *groupBox_2;
    QPushButton *relatedBtn;
    QLineEdit *relatedInput;
    QLineEdit *simInput;
    QPushButton *simBtn;
    QListWidget *graphOutput;
    QMenuBar *menubar;
    QStatusBar *statusbar;

    void setupUi(QMainWindow *MainWindow)
    {
        if (MainWindow->objectName().isEmpty())
            MainWindow->setObjectName("MainWindow");
        MainWindow->resize(800, 600);
        centralwidget = new QWidget(MainWindow);
        centralwidget->setObjectName("centralwidget");
        tabWidget = new QTabWidget(centralwidget);
        tabWidget->setObjectName("tabWidget");
        tabWidget->setGeometry(QRect(0, 0, 651, 581));
        tab_2 = new QWidget();
        tab_2->setObjectName("tab_2");
        fileTable = new QTableWidget(tab_2);
        fileTable->setObjectName("fileTable");
        fileTable->setGeometry(QRect(20, 80, 611, 401));
        fileTable->setSelectionBehavior(QAbstractItemView::SelectionBehavior::SelectRows);
        addPathBtn = new QPushButton(tab_2);
        addPathBtn->setObjectName("addPathBtn");
        addPathBtn->setGeometry(QRect(560, 50, 71, 20));
        removeBtn = new QPushButton(tab_2);
        removeBtn->setObjectName("removeBtn");
        removeBtn->setGeometry(QRect(20, 490, 111, 18));
        clearBtn = new QPushButton(tab_2);
        clearBtn->setObjectName("clearBtn");
        clearBtn->setGeometry(QRect(510, 490, 121, 20));
        label = new QLabel(tab_2);
        label->setObjectName("label");
        label->setGeometry(QRect(20, 30, 131, 16));
        pathInput = new QLineEdit(tab_2);
        pathInput->setObjectName("pathInput");
        pathInput->setGeometry(QRect(20, 50, 521, 20));
        tabWidget->addTab(tab_2, QString());
        tab = new QWidget();
        tab->setObjectName("tab");
        searchInput = new QLineEdit(tab);
        searchInput->setObjectName("searchInput");
        searchInput->setGeometry(QRect(60, 30, 301, 20));
        searchBtn = new QPushButton(tab);
        searchBtn->setObjectName("searchBtn");
        searchBtn->setGeometry(QRect(370, 30, 71, 20));
        aiCheckBox = new QCheckBox(tab);
        aiCheckBox->setObjectName("aiCheckBox");
        aiCheckBox->setGeometry(QRect(60, 66, 211, 21));
        aiCheckBox->setCheckable(true);
        aiCheckBox->setChecked(false);
        resultList = new QListWidget(tab);
        resultList->setObjectName("resultList");
        resultList->setGeometry(QRect(60, 90, 561, 192));
        scopeCombo = new QComboBox(tab);
        scopeCombo->addItem(QString());
        scopeCombo->addItem(QString());
        scopeCombo->setObjectName("scopeCombo");
        scopeCombo->setGeometry(QRect(450, 30, 171, 22));
        resultList_2 = new QLabel(tab);
        resultList_2->setObjectName("resultList_2");
        resultList_2->setGeometry(QRect(60, 305, 101, 21));
        aiOutputBox = new QTextBrowser(tab);
        aiOutputBox->setObjectName("aiOutputBox");
        aiOutputBox->setGeometry(QRect(60, 330, 561, 91));
        tabWidget->addTab(tab, QString());
        tab_3 = new QWidget();
        tab_3->setObjectName("tab_3");
        groupBox = new QGroupBox(tab_3);
        groupBox->setObjectName("groupBox");
        groupBox->setGeometry(QRect(10, 20, 311, 171));
        lblTotalFiles = new QLabel(groupBox);
        lblTotalFiles->setObjectName("lblTotalFiles");
        lblTotalFiles->setGeometry(QRect(20, 40, 131, 16));
        lblTotalWords = new QLabel(groupBox);
        lblTotalWords->setObjectName("lblTotalWords");
        lblTotalWords->setGeometry(QRect(20, 70, 141, 16));
        lblNodes = new QLabel(groupBox);
        lblNodes->setObjectName("lblNodes");
        lblNodes->setGeometry(QRect(20, 100, 151, 16));
        lblEdges = new QLabel(groupBox);
        lblEdges->setObjectName("lblEdges");
        lblEdges->setGeometry(QRect(20, 130, 151, 16));
        refereshStatsBtn = new QPushButton(groupBox);
        refereshStatsBtn->setObjectName("refereshStatsBtn");
        refereshStatsBtn->setGeometry(QRect(220, 30, 81, 20));
        groupBox_2 = new QGroupBox(tab_3);
        groupBox_2->setObjectName("groupBox_2");
        groupBox_2->setGeometry(QRect(10, 200, 311, 211));
        relatedBtn = new QPushButton(groupBox_2);
        relatedBtn->setObjectName("relatedBtn");
        relatedBtn->setGeometry(QRect(140, 20, 131, 20));
        relatedInput = new QLineEdit(groupBox_2);
        relatedInput->setObjectName("relatedInput");
        relatedInput->setGeometry(QRect(10, 20, 113, 20));
        simInput = new QLineEdit(groupBox_2);
        simInput->setObjectName("simInput");
        simInput->setGeometry(QRect(10, 50, 113, 20));
        simBtn = new QPushButton(groupBox_2);
        simBtn->setObjectName("simBtn");
        simBtn->setGeometry(QRect(140, 50, 131, 18));
        graphOutput = new QListWidget(groupBox_2);
        graphOutput->setObjectName("graphOutput");
        graphOutput->setGeometry(QRect(10, 80, 261, 111));
        tabWidget->addTab(tab_3, QString());
        MainWindow->setCentralWidget(centralwidget);
        menubar = new QMenuBar(MainWindow);
        menubar->setObjectName("menubar");
        menubar->setGeometry(QRect(0, 0, 800, 17));
        MainWindow->setMenuBar(menubar);
        statusbar = new QStatusBar(MainWindow);
        statusbar->setObjectName("statusbar");
        MainWindow->setStatusBar(statusbar);

        retranslateUi(MainWindow);

        tabWidget->setCurrentIndex(1);


        QMetaObject::connectSlotsByName(MainWindow);
    } // setupUi

    void retranslateUi(QMainWindow *MainWindow)
    {
        MainWindow->setWindowTitle(QCoreApplication::translate("MainWindow", "MainWindow", nullptr));
        addPathBtn->setText(QCoreApplication::translate("MainWindow", "Add Files", nullptr));
        removeBtn->setText(QCoreApplication::translate("MainWindow", "Remove Selected", nullptr));
        clearBtn->setText(QCoreApplication::translate("MainWindow", "Clear All", nullptr));
        label->setText(QCoreApplication::translate("MainWindow", "Paste Paths", nullptr));
        pathInput->setPlaceholderText(QCoreApplication::translate("MainWindow", "C:/folder/file1.txt; C:/folder/file2.docx", nullptr));
        tabWidget->setTabText(tabWidget->indexOf(tab_2), QCoreApplication::translate("MainWindow", "File Manager", nullptr));
        searchInput->setPlaceholderText(QCoreApplication::translate("MainWindow", "Enter Your Query...", nullptr));
        searchBtn->setText(QCoreApplication::translate("MainWindow", "Search", nullptr));
        aiCheckBox->setText(QCoreApplication::translate("MainWindow", "Enable AI Analysis", nullptr));
        scopeCombo->setItemText(0, QCoreApplication::translate("MainWindow", "Search All Files", nullptr));
        scopeCombo->setItemText(1, QCoreApplication::translate("MainWindow", "Search Selected Only", nullptr));

        scopeCombo->setCurrentText(QCoreApplication::translate("MainWindow", "Search All Files", nullptr));
        resultList_2->setText(QCoreApplication::translate("MainWindow", "Ai Analysis Result:", nullptr));
        tabWidget->setTabText(tabWidget->indexOf(tab), QCoreApplication::translate("MainWindow", "Search and AI", nullptr));
        groupBox->setTitle(QCoreApplication::translate("MainWindow", "System Statistics", nullptr));
        lblTotalFiles->setText(QCoreApplication::translate("MainWindow", "Files Loaded: 0", nullptr));
        lblTotalWords->setText(QCoreApplication::translate("MainWindow", "Total Words: 0", nullptr));
        lblNodes->setText(QCoreApplication::translate("MainWindow", "Graph Nodes: 0", nullptr));
        lblEdges->setText(QCoreApplication::translate("MainWindow", "Graph Edges: 0", nullptr));
        refereshStatsBtn->setText(QCoreApplication::translate("MainWindow", "Refresh", nullptr));
        groupBox_2->setTitle(QCoreApplication::translate("MainWindow", "Graph Algorithms", nullptr));
        relatedBtn->setText(QCoreApplication::translate("MainWindow", "Find Related Words", nullptr));
        relatedInput->setPlaceholderText(QCoreApplication::translate("MainWindow", "Enter word...", nullptr));
        simInput->setPlaceholderText(QCoreApplication::translate("MainWindow", "Enter File ID...", nullptr));
        simBtn->setText(QCoreApplication::translate("MainWindow", "Find Similar Files", nullptr));
        tabWidget->setTabText(tabWidget->indexOf(tab_3), QCoreApplication::translate("MainWindow", "Statistics and Graphs", nullptr));
    } // retranslateUi

};

namespace Ui {
    class MainWindow: public Ui_MainWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MAINWINDOW_H
