#include "mainwindow.h"
#include <QInputDialog>
#include <QMessageBox>


/*
неудачная попытка создать меню входа
MainWindow::MainMenuWidget(QWidget *parent)
        : QWidget(parent) {

        layout = new QVBoxLayout(this);
        QPushButton *openButton = new QPushButton("Открыть файл", this);
        QPushButton *newFileButton = new QPushButton("Создать новый файл", this);
        QPushButton *mergeButton = new QPushButton("Создать новый файл", this);
        model = new QStandardItemModel(3, 4, this);
        layout->addWidget(openButton);
        layout->addWidget(newFileButton);
        layout->addWidget(mergeButton);

        connect(openButton, &QPushButton::clicked, this,());

*/


MainWindow::MainWindow(QWidget *parent)
    : QWidget(parent) //создание объекта класса
    //и определение всех внутренных составляющих
{
    setWindowTitle("БАЗА ДАННЫХ"); //заголовок
    setMinimumHeight(600);  //размеры
    setMinimumWidth(1000);

    //определяем всё, что объявлено в классе

    layout = new QVBoxLayout(this);
    model = new QStandardItemModel(0, 0, this);
    statusBar = new QStatusBar(this);
    statusBar2 = new QStatusBar(this);
    menuBar = new QMenuBar(this);
    toolBar = new QToolBar(this);
    searchButton = new QPushButton(this);
    searchLineEdit = new QLineEdit(this);


    //вызов функций

    setupUI();
    setupMenu();
}

void MainWindow::setupUI()
{
    func_table(model, func_array, 0);//новая пустая таблица

    //вид таблицы
    view = new QTableView(this);
    view->setModel(model);
    view->setColumnWidth(0, 200);
    view->setColumnWidth(1, 300);
    view->setColumnWidth(2, 200);
    view->setColumnWidth(3, 200);
    view->setSelectionBehavior(QAbstractItemView::SelectRows);
    view->setSelectionMode(QAbstractItemView::MultiSelection);
    // Устанавливаем цвет фона (background-color) и цвет текста (color)
    view->setStyleSheet(
        "QHeaderView::section {"
        "    background-color: #dfff11;"  /* Зеленый фон */
        "    color: black;"              /* чёрный текст */
        "    border: 1px solid #6c6c6c;" /* Граница, чтобы заголовки не сливались */
        "    padding: 4px;"              /* Отступы */
        "}"
    );

        //размещение компонентов
    layout->addWidget(menuBar);
    layout->addWidget(toolBar);
    layout->addWidget(view);
    layout->addWidget(statusBar);
    layout->addWidget(statusBar2);


    statusBar->showMessage("Готово", 2000);
    statusBar2->showMessage(QString("Количество записей: %1").arg(model->rowCount()));


}

void MainWindow::setupMenu()
{
    //три меню
    QMenu* FileMenu = menuBar->addMenu("&Файл");
    QMenu* OperationMenu = menuBar->addMenu("&Операции");
    QMenu* AboutMenu = menuBar->addMenu("&О программе");


    //создание действий
    QAction* saveAction = new QAction("&Сохранить как");
    QAction* saveBasicAction = new QAction("&Сохранить");
    QAction* openAction = new QAction("&Открыть файл");
    QAction* newFileAction = new QAction("&Создать новый файл");
    QAction* mergeFileAction = new QAction("&Объединить файлы");
    QAction* addAction = new QAction("&Добавить запись");
    QAction* deleteAction = new QAction("&Удалить запись");
    QAction* redactAction = new QAction("&Редактировать запись");

    searchLineEdit->setPlaceholderText("Введите текст для поиска...");//текст по умолчанию для поисковой строки

    //создание кнопок для тулбар

    QPushButton* saveButton = new QPushButton();
    QPushButton* openButton = new QPushButton();
    QPushButton* newFileButton = new QPushButton();
    QPushButton* mergeFileButton = new QPushButton();
    QPushButton* addButton = new QPushButton();
    QPushButton* deleteButton = new QPushButton();
    QPushButton* redactButton = new QPushButton();

    // Привязываем QAction к QPushButton
    saveButton->setIcon(saveAction->icon());  // Устанавливаем иконку
    saveButton->setToolTip(saveAction->toolTip());  // Устанавливаем подсказку
    connect(saveButton, &QPushButton::clicked, saveAction, &QAction::trigger);  // Привязываем сигнал clicked кнопки к сигналу trigger действия


    openButton->setIcon(openAction->icon());
    openButton->setToolTip(openAction->toolTip());
    connect(openButton, &QPushButton::clicked, openAction, &QAction::trigger);

    newFileButton->setIcon(newFileAction->icon());
    newFileButton->setToolTip(newFileAction->toolTip());
    connect(newFileButton, &QPushButton::clicked, newFileAction, &QAction::trigger);

    mergeFileButton->setIcon(mergeFileAction->icon());
    mergeFileButton->setToolTip(mergeFileAction->toolTip());
    connect(mergeFileButton, &QPushButton::clicked, mergeFileAction, &QAction::trigger);

    addButton->setIcon(addAction->icon());
    addButton->setToolTip(addAction->toolTip());
    connect(addButton, &QPushButton::clicked, addAction, &QAction::trigger);

    deleteButton->setIcon(deleteAction->icon());
    deleteButton->setToolTip(deleteAction->toolTip());
    connect(deleteButton, &QPushButton::clicked, deleteAction, &QAction::trigger);

    redactButton->setIcon(redactAction->icon());
    redactButton->setToolTip(redactAction->toolTip());
    connect(redactButton, &QPushButton::clicked, redactAction, &QAction::trigger);





    //добавление в меню работы с файлами и в меню операций
    FileMenu->addAction(saveBasicAction);
    FileMenu->addAction(saveAction);
    FileMenu->addAction(openAction);
    FileMenu->addAction(newFileAction);
    FileMenu->addAction(mergeFileAction);
    OperationMenu->addAction(addAction);
    OperationMenu->addAction(deleteAction);
    OperationMenu->addAction(redactAction);

    //отдельно редактировала меню о программе

    QAction* aboutAction1 = new QAction("Курсовая работа по объекто-ориентированному программированию.");
    QAction* aboutAction2 = new QAction("Работу выполнила ученица 2 курса Копылова Е.П. (ИКПИ-42)");
    AboutMenu->addAction(aboutAction1);
    AboutMenu->addAction(aboutAction2);


    //установка подсказок
    saveAction->setToolTip("Сохранить как");
    saveBasicAction->setToolTip("Сохранить");
    openAction->setToolTip("Загрузить базу из файла");
    newFileAction->setToolTip("Создать новый файл");
    mergeFileAction->setToolTip("Объединить файлы");
    addAction->setToolTip("Добавить запись");
    deleteAction->setToolTip("Удалить выбранную запись");
    redactAction->setToolTip("Редактировать выбранную запись");

    // подключаем hovered, чтобы подсказки могли работать в меню
    // но! подсказки только в строке состояния
    connect(FileMenu, &QMenu::hovered, [this](QAction* action) {
        statusBar->showMessage(action->toolTip());
    });

    connect(OperationMenu, &QMenu::hovered, [this](QAction* action) {
        statusBar->showMessage(action->toolTip());
    });

    // иконки для действий
    saveBasicAction->setIcon(QIcon("icons/save.png"));      // Сохранить
    saveAction->setIcon(QIcon("icons/save.png"));      // Сохранить как
    openAction->setIcon(QIcon("icons/open.png"));      // Открыть
    newFileAction->setIcon(QIcon("icons/new.png"));    // Новый файл
    mergeFileAction->setIcon(QIcon("icons/merge.png"));// Объединить
    addAction->setIcon(QIcon("icons/add.png"));        // Добавить
    deleteAction->setIcon(QIcon("icons/delete.png"));  // Удалить
    redactAction->setIcon(QIcon("icons/edit.png"));    // Редактировать

    searchButton->setIcon(QIcon("icons/search.png")); //поиск


    //добавление кнопок на тулбар
    toolBar->addAction(saveBasicAction);
    //toolBar->addAction(saveAction); была оставлена только в менюбар во избежание повтора интерфейса
    toolBar->addAction(openAction);
    toolBar->addAction(newFileAction);
    toolBar->addAction(mergeFileAction);
    toolBar->addAction(addAction);
    toolBar->addAction(deleteAction);
    toolBar->addAction(redactAction);



    toolBar->setToolButtonStyle(Qt::ToolButtonIconOnly); //в тулбар показываются только картинки

    toolBar->addWidget(searchLineEdit); //добавление инструментов поиска
    toolBar->addWidget(searchButton);





    //много коннектов. почти каждый раз обновляются строки состояния
    //первая отвечает за то, какое действие соверщилось(-ется)
    //вторая показывает кол-во записей в текущей открытой таблице

    QObject::connect(addAction, &QAction::triggered, [this]() {
        addFunctionToTable(model);
        statusBar->showMessage("Функция добавлена", 5000);
        statusBar2->showMessage(QString("Количество записей: %1").arg(model->rowCount()));
    });

    QObject::connect(saveAction, &QAction::triggered, [this]() {
        saveTableToFile(model, &currentFileName);
        updateWindowTitle(); // Обновляем заголовок окна
        statusBar->showMessage("Файл сохранён", 5000);
        statusBar2->showMessage(QString("Количество записей: %1").arg(model->rowCount()));
    });

    QObject::connect(openAction, &QAction::triggered, [this]() {
        openFileToTable(model, view, &currentFileName);
        updateWindowTitle(); // Обновляем заголовок окна
        statusBar->showMessage("Файл открыт", 5000);
        statusBar2->showMessage(QString("Количество записей: %1").arg(model->rowCount()));
    });

    QObject::connect(newFileAction, &QAction::triggered, [this]() {
        sureOpenFile(model);
        currentFileName.clear(); // Очищаем текущий путь к файлу
        //currentFileName = "Новый файл"; // Устанавливаем имя по умолчанию
        model->clear();
        func_table(model, func_array, 0);
        view->setColumnWidth(0, 200);
        view->setColumnWidth(1, 300);
        view->setColumnWidth(2, 200);
        view->setColumnWidth(3, 200);
        updateWindowTitle(); // Обновляем заголовок окна
        statusBar->showMessage("Новый файл создан", 5000);
        statusBar2->showMessage(QString("Количество записей: %1").arg(model->rowCount()));
    });

    QObject::connect(mergeFileAction, &QAction::triggered, [this]() {
        mergeFiles();
        statusBar->showMessage("Файлы объединены", 5000);
        statusBar2->showMessage(QString("Количество записей: %1").arg(model->rowCount()));
    });

    QObject::connect(deleteAction, &QAction::triggered, [this]() {
        deleteSelectedRow(model, view);
        statusBar->showMessage("Записи были удалены", 5000);
        statusBar2->showMessage(QString("Количество записей: %1").arg(model->rowCount()));
    });

    QObject::connect(redactAction, &QAction::triggered, [this]() {
        statusBar->showMessage("Режим редактирования");
        redactSelectedRow(model, view);
        statusBar->showMessage("Записи были редактированы", 5000);
        statusBar2->showMessage(QString("Количество записей: %1").arg(model->rowCount()));
    });

    QObject::connect(saveBasicAction, &QAction::triggered, [this]() {
        statusBar->showMessage("Сохранить");
        saveTable(model, currentFileName);
        statusBar->showMessage("Записи были сохранены", 5000);
        statusBar2->showMessage(QString("Количество записей: %1").arg(model->rowCount()));
    });


    //коннект кнопки поиска
    QObject::connect(searchButton, &QPushButton::clicked, [this]() {
                     performSearch(model, view, searchLineEdit);
                     statusBar->showMessage("Найденные записи:", 5000);
                     statusBar2->showMessage(QString("Количество записей: %1").arg(model->rowCount()));
    }

    );

}

void MainWindow::updateWindowTitle()
{
    if (currentFileName.isEmpty())
        setWindowTitle("БАЗА ДАННЫХ [Новый файл]");
    else
        setWindowTitle("БАЗА ДАННЫХ - " + currentFileName);
}


