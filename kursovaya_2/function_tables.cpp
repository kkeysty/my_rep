#include <iostream>
#include <stdexcept>
#include <algorithm>
#include <cstring>
#include "Function.h"
#include <QApplication>
#include <QTableView>
#include <QStandardItemModel>

void part_of_table(QStandardItemModel *  model, Function my_func, int i)
{
    model->setItem(i, 0, new QStandardItem(my_func.get_name()));
    model->setItem(i, 1, new QStandardItem(QString::number(my_func.get_params())));
    model->setItem(i, 2, new QStandardItem(my_func.types_to_line()));
    model->setItem(i, 3, new QStandardItem(my_func.get_return_type()));
}

void table(QStandardItemModel * model, Function * functions_array, int num)
{
            // Устанавливаем заголовки таблицы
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
