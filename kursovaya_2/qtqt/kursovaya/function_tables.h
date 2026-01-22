#include <iostream>
#include <stdexcept>
#include <algorithm>
#include <QMainWindow>
#include <QLineEdit>
#include <QPushButton>
#include <QMenu>
#include <QMenuBar>
#include <QToolBar>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QWidget>
#include <QLabel>
#include "dynamic_array.h"
#ifndef FUNCTION_TABLES_H
#define FUNCTION_TABLES_H
void openFileToTable(QStandardItemModel* model, QTableView* view, QString * currentFileName);
void saveTableToFile(QStandardItemModel* model, QString * currentFileName);
void part_of_table(QStandardItemModel *  model, Function my_func, int i);
void func_table(QStandardItemModel * model, DynamicArray<Function> functions_array, int num);
void addFunctionToTable(QStandardItemModel* model);
char** qStringListToCharArray(const QStringList& qStringList);
void mergeFilesToNewFile(const QString &filePath1, const QString &filePath2, const QString &outputFilePath);
void mergeFiles();
void deleteSelectedRow(QStandardItemModel* model, QTableView* view);
void redactSelectedRow(QStandardItemModel* model, QTableView* view);
void sureOpenFile(QStandardItemModel* model);
void updateStatusBar(QStatusBar* statusBar, int rowCount);
void performSearch(QStandardItemModel* model, QTableView* view, QLineEdit* searchLineEdit);
void saveTable(QStandardItemModel* model, const QString& currentFileName);


#endif
