#include <iostream>
#include <stdexcept>
#include <algorithm>
#include "dynamic_array.h"
#ifndef FUNCTIONS_H
#define FUNCTIONS_H

class Function{
private:
    char * name; //не используется typename так как функции должны быть для люого языка программирования
    char ** types;
    int params;
    char * return_type;

public:
    //конструкторы
    Function();
    Function(char * name_, char ** types_, int params_, char * return_type_ );

    Function(const Function& other);

    //деструктор


    ~Function();

    //оператор присваивания

    Function& operator=(const Function& other);

    //методы доступа

    char * get_name();

    char ** get_types();

    char * get_return_type();

    int get_params();


    void set_name(char * name_);

    //типы вводимых данных и их кол-во вводятся одновременно
    void set_types(char ** types_, int params);

    void set_return_type(char * return_type_);



    //метод ввода с консоли (на всякий случай)

    void console_input();

    //метод вывода (на всякий случай)


    void print();

    char * types_to_line();




};

#endif
