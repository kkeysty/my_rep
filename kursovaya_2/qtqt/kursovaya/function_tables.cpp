#include <iostream>
#include <stdexcept>
#include <cstring>
#include <algorithm>
#include <cstring>
#include "Function.h"
#include "dynamic_array.h"
#include <QApplication>
#include <QTableView>
#include <QStandardItemModel>
#include <QPushButton>
#include <QVBoxLayout>
#include <QInputDialog>
#include <QMessageBox>
#include <QFile>
#include <QTextStream>
#include <QFileDialog>
#include <QDoubleValidator>
#include <QStatusBar>
#include <QFileInfo>
#include <QDebug>

// Функция для преобразования QStringList в char**
char** qStringListToCharArray(const QStringList& qStringList) {
    char** charArray = new char*[qStringList.size()];
    for (int i = 0; i < qStringList.size(); ++i) {
        // Преобразуем QString в QByteArray, затем в const char*,
        // и копируем строку с выделением памяти
        charArray[i] = strdup(qStringList[i].toUtf8().constData());
    }
    return charArray;
}


void part_of_table(QStandardItemModel *  model, Function my_func, int i)
{
    model->setItem(i, 0, new QStandardItem(my_func.get_name()));
    model->setItem(i, 1, new QStandardItem(QString::number(my_func.get_params())));
    model->setItem(i, 2, new QStandardItem(my_func.types_to_line()));
    model->setItem(i, 3, new QStandardItem(my_func.get_return_type()));
}

void func_table(QStandardItemModel * model, DynamicArray<Function> functions_array, int num)
{
            // Устанавливаем заголовки таблицы
    model->setColumnCount(4);
    model->setHeaderData(0, Qt::Horizontal, "Название функции");
    model->setHeaderData(1, Qt::Horizontal, "Количество вводимых параметров");
    model->setHeaderData(2, Qt::Horizontal, "Типы вводимых параметров");
    model->setHeaderData(3, Qt::Horizontal, "Тип возвращаемого зачения");

    for (int i = 0; i< num; i ++ ) //каждая функция вписывается в таблицу
        {
            part_of_table(model, functions_array[i], i);
        }
        return;
}


void saveTableToFile(QStandardItemModel* model, QString* currentFileName) {
    try {
        // Открываем диалог для выбора пути и имени файла
        QString filePath = QFileDialog::getSaveFileName(
            nullptr,
            "Сохранить таблицу",
            "",
            "Текстовые файлы (*.txt);;Все файлы (*.*)"
        );

        if (filePath.isEmpty()) {
            return; // Пользователь отменил сохранение
        }

        // Открываем файл для записи
        QFile file(filePath);
        if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
            throw std::runtime_error("Не удалось открыть файл для записи!");
        }

        *currentFileName = QFileInfo(filePath).fileName(); // Сохраняем имя файла

        // Создаём поток для записи
        QTextStream out(&file);

        // Записываем заголовки
        for (int col = 0; col < model->columnCount(); ++col) {
            out << model->headerData(col, Qt::Horizontal).toString() << "\t";
        }
        out << "\n";

        // Записываем данные
        for (int row = 0; row < model->rowCount(); ++row) {
            for (int col = 0; col < model->columnCount(); ++col) {
                QModelIndex index = model->index(row, col);
                out << model->data(index).toString() << "\t";
            }
            out << "\n";
        }

        file.close();
        QMessageBox::information(nullptr, "Успех", "Данные успешно сохранены!");
    }
    catch (const std::exception& e) {
        QMessageBox::warning(nullptr, "Ошибка", e.what());
    }
    catch (...) {
        QMessageBox::warning(nullptr, "Ошибка", "Произошла неизвестная ошибка!");
    }
}


void saveTable(QStandardItemModel* model, const QString& currentFileName) {
    // Проверяем, что имя файла не пустое
    if (currentFileName.isEmpty()) {
        QMessageBox::warning(nullptr, "Ошибка", "Имя файла не указано!");
        return;
    }

    // Открываем файл для записи
    QFile file(currentFileName);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        QMessageBox::warning(nullptr, "Ошибка", "Не удалось открыть файл для записи!");
        return;
    }

    // Создаём поток для записи
    QTextStream out(&file);

    // Записываем заголовки
    for (int col = 0; col < model->columnCount(); ++col) {
        out << model->headerData(col, Qt::Horizontal).toString() << "\t";
    }
    out << "\n";

    // Записываем данные
    for (int row = 0; row < model->rowCount(); ++row) {
        for (int col = 0; col < model->columnCount(); ++col) {
            QModelIndex index = model->index(row, col);
            out << model->data(index).toString() << "\t";
        }
        out << "\n";
    }

    file.close();
    QMessageBox::information(nullptr, "Успех", "Данные успешно сохранены!");
}


void sureOpenFile(QStandardItemModel* model)
{

        // Диалог подтверждения открытия/сохранения
        QMessageBox::StandardButton reply;
        reply = QMessageBox::question(nullptr, "Подтверждение открытия файла",
                                        "Сохранить открытый файл перед открытием нового? Все несохранённые данные будут утеряны.", //утеряннф с н или нн?
                                         QMessageBox::Yes | QMessageBox::No);

        if (reply == QMessageBox::Yes) { saveTableToFile(model, nullptr); }
}


void openFileToTable(QStandardItemModel* model, QTableView* view, QString * currentFileName) {
        sureOpenFile(model); //спрашиваем, хочет ли пользователь сохранить файл
        QString filePath = QFileDialog::getOpenFileName(
        nullptr,
        "Открыть файл",
        "",
        "Текстовые файлы (*.txt);;Все файлы (*.*)"
    );

    *currentFileName = QFileInfo(filePath).fileName(); // Сохраняем имя файла

    if (filePath.isEmpty()) {
        return;
    }
    QFile file(filePath);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        QMessageBox::warning(nullptr, "Ошибка", "Не удалось открыть файл для чтения!");
        return;
    }
    model->clear();
    QTextStream in(&file);
    QString headerLine = in.readLine(); // Пропускаем заголовок
    DynamicArray<Function> read_funcs_array;
    int row = 0;
    try {
        while (!in.atEnd() && row < 1000) {
            QString line = in.readLine();
            QStringList fields = line.split("\t");
            qDebug() << "Прочитана функция:" << fields[0] << "с типами:" << fields[2];
            if (fields.size() < 4) {
                QMessageBox::warning(nullptr, "Ошибка", "Некорректный формат строки в файле!");
                continue;
            }
            QStringList typesList = fields[2].split(", ");
            if (typesList.isEmpty()) {
                QMessageBox::warning(nullptr, "Ошибка", "Некорректный формат типов!");
                continue;
            }
            char** read_types = new char*[typesList.size()];
            for (int i = 0; i < typesList.size(); ++i) {
                read_types[i] = strdup(typesList[i].toUtf8().constData());
            }
            char* name = strdup(fields[0].toUtf8().constData());
            char* returnType = strdup(fields[3].toUtf8().constData());
            Function new_func;
            new_func.set_name(name);
            new_func.set_types(read_types, typesList.size());
            new_func.set_return_type(returnType);
            read_funcs_array.push_back(new_func);

            row++;
                    }
                } catch (const std::exception& e) {
                    QMessageBox::warning(nullptr, "Ошибка", QString("Произошла ошибка: %1").arg(e.what()));
                    file.close();
                    return;
                }
                func_table(model, read_funcs_array, row);
                // Освобождаем память
                /*for (int i = 0; i < row; ++i) {
                    char** types = read_funcs_array[i].get_types();
                    int params = read_funcs_array[i].get_params();
                    for (int j = 0; j < params; ++j) {
                        free(types[j]);
                    }
                    delete[] types;
                    free(const_cast<char*>(read_funcs_array[i].get_name()));
                    free(const_cast<char*>(read_funcs_array[i].get_return_type()));
                }
                */
    view->setColumnWidth(0, 200);
    view->setColumnWidth(1, 300);
    view->setColumnWidth(2, 200);
    view->setColumnWidth(3, 200);
    file.close();
}




// Слот для обработки нажатия кнопки
void addFunctionToTable(QStandardItemModel* model) {
    // Диалог для ввода имени функции
    bool ok;
    QString name = QInputDialog::getText(nullptr, "Добавление функции", "Введите имя функции:", QLineEdit::Normal, "", &ok);
    if (!ok || name.isEmpty()) return;
    //QString name = QInputDialog::getText(...);
    char* name_ = strdup(name.toUtf8().constData()); // strdup выделяет память и копирует строку



    // Диалог для ввода количества аргументов
    int argCount = QInputDialog::getInt(nullptr, "Добавление функции", "Введите количество аргументов:", 0, 0, 100, 1, &ok);
    if (!ok) return;

    // Диалог для ввода типов аргументов
    char * argTypes[argCount];
    for (int i = 0; i < argCount; i++) {
        QString argType = QInputDialog::getText(nullptr, "Добавление функции", QString("Введите тип аргумента %1:").arg(i + 1), QLineEdit::Normal, "", &ok);
        if (!ok || argType.isEmpty()) return;
        argTypes[i] = strdup(argType.toUtf8().constData());
    }

    // Диалог для ввода типа возвращаемого значения
    QString returnType = QInputDialog::getText(nullptr, "Добавление функции", "Введите тип возвращаемого значения:", QLineEdit::Normal, "", &ok);
    if (!ok || returnType.isEmpty()) return;
    char *return_type_ = strdup(returnType.toUtf8().data());



    //создание нового объекта класса function

    Function new_func(name_, argTypes, argCount, return_type_);
    // Добавление данных в модель
    int row = model->rowCount();

    part_of_table(model, new_func, row);
    return;

}



void mergeFilesToNewFile(const QString &filePath1, const QString &filePath2, const QString &outputFilePath) {
    QFile file1(filePath1);
    QFile file2(filePath2);
    QFile outputFile(outputFilePath);

    // Открываем файлы для чтения
    if (!file1.open(QIODevice::ReadOnly | QIODevice::Text)) {
        QMessageBox::warning(nullptr, "Ошибка", "Не удалось открыть первый файл для чтения!");
        return;
    }
    if (!file2.open(QIODevice::ReadOnly | QIODevice::Text)) {
        QMessageBox::warning(nullptr, "Ошибка", "Не удалось открыть второй файл для чтения!");
        file1.close();
        return;
    }
    // Открываем файл для записи
    if (!outputFile.open(QIODevice::WriteOnly | QIODevice::Text)) {
        QMessageBox::warning(nullptr, "Ошибка", "Не удалось открыть файл для записи!");
        file1.close();
        file2.close();
        return;
    }

    QTextStream in1(&file1);
    QTextStream in2(&file2);
    QTextStream out(&outputFile);

    // Записываем заголовок из первого файла
    QString headerLine = in1.readLine();
    out << headerLine << "\n";

    // Копируем данные из первого файла (кроме заголовка)
    while (!in1.atEnd()) {
        QString line = in1.readLine();
        out << line << "\n";
    }

    // Пропускаем заголовок второго файла
    in2.readLine();

    // Копируем данные из второго файла (кроме заголовка)
    while (!in2.atEnd()) {
        QString line = in2.readLine();
        out << line << "\n";
    }

    // Закрываем файлы
    file1.close();
    file2.close();
    outputFile.close();

    QMessageBox::information(nullptr, "Успех", "Файлы успешно объединены!");
}


void mergeFiles(){
QString filePath1 = QFileDialog::getOpenFileName(nullptr, "Выберите первый файл", "", "Текстовые файлы (*.txt)");
QString filePath2 = QFileDialog::getOpenFileName(nullptr, "Выберите второй файл", "", "Текстовые файлы (*.txt)");
QString outputFilePath = QFileDialog::getSaveFileName(nullptr, "Сохранить объединённый файл", "", "Текстовые файлы (*.txt)");
mergeFilesToNewFile(filePath1, filePath2, outputFilePath);
}



void deleteSelectedRow(QStandardItemModel* model, QTableView* view)
{
        QModelIndexList selectedRows = view->selectionModel()->selectedRows();
        if (selectedRows.isEmpty()) {
            QMessageBox::warning(nullptr, "Ошибка", "Не выбрана ни одна строка для удаления!");
            return;
        }
        // Диалог подтверждения удаления
        QMessageBox::StandardButton reply;
        if (selectedRows.size() == 1) {
            reply = QMessageBox::question(nullptr, "Подтверждение удаления",
                                         "Вы уверены, что хотите удалить выбранную строку?",
                                         QMessageBox::Yes | QMessageBox::No);
        } else {
            reply = QMessageBox::question(nullptr, "Подтверждение удаления",
                                         QString("Вы уверены, что хотите удалить %1 выбранные строки?").arg(selectedRows.size()),
                                         QMessageBox::Yes | QMessageBox::No);
        }
        if (reply == QMessageBox::Yes) {
            // Сортируем индексы в обратном порядке для корректного удаления
            QList<int> rows;
            for (const QModelIndex &index : selectedRows) {
                rows.append(index.row());
            }

            // Сортируем в обратном порядке и удаляем
            std::sort(rows.begin(), rows.end(), std::greater<int>());
            for (int row : rows) {
                model->removeRow(row);
            }

            if (selectedRows.size() == 1) {
                QMessageBox::information(nullptr, "Успех", "Запись успешно удалена!");
            } else {
                QMessageBox::information(nullptr, "Успех", QString("%1 записи успешно удалены!").arg(selectedRows.size()));
            }
        }


}



void redactSelectedRow(QStandardItemModel* model, QTableView* view)
{
        QModelIndexList selectedRows = view->selectionModel()->selectedRows();
        if (selectedRows.isEmpty()) {
            QMessageBox::warning(nullptr, "Ошибка", "Не выбрана ни одна строка для редактирования!");
            return;
        }
        // Диалог подтверждения удаления
        QMessageBox::StandardButton reply;
        if (selectedRows.size() == 1) {
            reply = QMessageBox::question(nullptr, "Подтверждение редактирование",
                                         "Вы уверены, что хотите редактировать выбранную строку?",
                                         QMessageBox::Yes | QMessageBox::No);
        } else {
            QMessageBox::warning(nullptr, "Ошибка", "Выберите одну строку для редактирования!");
            return;
        }
        if (reply == QMessageBox::Yes) {
                // Диалог для ввода имени функции
            bool ok;
            QString name = QInputDialog::getText(nullptr, "Редактирование функции", "Введите имя функции:", QLineEdit::Normal, "", &ok);
            if (!ok || name.isEmpty()) return;
            //QString name = QInputDialog::getText(...);
            char* name_ = strdup(name.toUtf8().constData()); // strdup выделяет память и копирует строку




            // Диалог для ввода количества аргументов
            int argCount = QInputDialog::getInt(nullptr, "Редактирование функции", "Введите количество аргументов:", 0, 0, 100, 1, &ok);
            if (!ok) return;

            // Диалог для ввода типов аргументов
            char * argTypes[argCount];
            for (int i = 0; i < argCount; i++) {
                QString argType = QInputDialog::getText(nullptr, "Редактирование функции", QString("Введите тип аргумента %1:").arg(i + 1), QLineEdit::Normal, "", &ok);
                if (!ok || argType.isEmpty()) return;
                argTypes[i] = strdup(argType.toUtf8().constData());
            }

            // Диалог для ввода типа возвращаемого значения
            QString returnType = QInputDialog::getText(nullptr, "Редактирование функции", "Введите тип возвращаемого значения:", QLineEdit::Normal, "", &ok);
            if (!ok || returnType.isEmpty()) return;
            char *return_type_ = strdup(returnType.toUtf8().data());



        QList<int> rows;
        for (const QModelIndex &index : selectedRows) {

                Function new_func(name_, argTypes, argCount, return_type_);
        // Добавление данных в модель

                part_of_table(model, new_func, index.row());
            }


        return;

        }
}

void updateStatusBar(QStatusBar* statusBar, int rowCount) {
    statusBar->showMessage(QString("Количество записей: %1").arg(rowCount));
}


void performSearch(QStandardItemModel* model, QTableView* view, QLineEdit* searchLineEdit)
{
    QString searchText = searchLineEdit->text().trimmed(); //забираем текст у lineedit
    if (searchText.isEmpty()) {
        // Если поле поиска пустое, показываем все строки
        for (int row = 0; row < model->rowCount(); ++row) {
            view->setRowHidden(row, false);
        }
        return;
    }

    // Фильтруем строки
    for (int row = 0; row < model->rowCount(); ++row) { //проход по строкам
        bool rowMatches = false; //изначально неверно
        for (int col = 0; col < model->columnCount(); ++col) { //проход по колоннам
            QModelIndex index = model->index(row, col); //индекс элемента таблицы, на котором сейчас цикл
            QString cellText = model->data(index).toString(); //забираем у этого элемента текст
            if (cellText.contains(searchText, Qt::CaseInsensitive)) { //если в этом тексте есть искомый
                rowMatches = true;
                break;
            }
        }
        // Скрываем строку, если она не подходит под условие поиска
        view->setRowHidden(row, !rowMatches); //прячем те, где rowMatches false
    }
}


