#ifndef MAINWINDOW_H
#define MAINWINDOW_H
#include <QWidget>
#include <QTableView>
#include <QStandardItemModel>
#include <QStatusBar>
#include <QMenuBar>
#include <QToolBar>
#include <QAction>
#include <QVBoxLayout>
#include <QCloseEvent>
#include "Function.h"
#include "function_tables.h"
#include "dynamic_array.h"

// Виджет первого
/*
неудачная попытка создать меню входа
class MainMenuWidget : public QWidget { //наследуется от qwidget
    Q_OBJECT
public:
    MainMenuWidget(QWidget *parent = nullptr) : QWidget(parent) {
        QVBoxLayout *layout;
        QStandardItemModel *model; //таблица


        layout->addWidget(openButton);
        layout->addWidget(newButton);

        connect(openButton, &QPushButton::clicked, this, &MainMenuWidget::openFileRequested);
        connect(newButton, &QPushButton::clicked, this, &MainMenuWidget::newFileRequested);
    }
};
*/

class MainWindow : public QWidget //наследуется от qwidget
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);

private:
    QTableView *view;          //вид таблицы
    QStandardItemModel *model; //таблица
    QStatusBar *statusBar;      //статусбары
    QStatusBar *statusBar2;
    QMenuBar *menuBar;          //меню
    QVBoxLayout *layout;        //лэйаут
    DynamicArray<Function> func_array; //динамический массив, им заполняется таблица, поэтому пустой при открытии
    QToolBar *toolBar;
    QPushButton *searchButton; //кнопка для поиска по таблице
    QLineEdit *searchLineEdit; // поле для ввода текста поиска
    QString currentFileName;    //текущий открытый файл
    bool isFileSaved = true; //следит за сохранением файла


    void setupUI();  //установка ui (на вс случай)
    void setupMenu();  //установка меню И коннект сигналов
    void updateWindowTitle(); //обновление заголовка окна
    //void MainWindow::closeEvent(QCloseEvent *event, QStandartItemModel* model, QString currentFileName); //закрытие окна

};

#endif // MAINWINDOW_H
