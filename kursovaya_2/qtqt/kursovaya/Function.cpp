#include <iostream>
#include <stdexcept>
#include <algorithm>
#include <cstring>
#include "Function.h"

    //конструкторы
Function::Function() {
    name = nullptr;
    types = nullptr;
    params = 0;
    return_type = nullptr;
}

Function::Function(char * name_, char ** types_, int params_, char * return_type_ ) {
    name = new char[strlen(name_) + 1];
    strcpy(name, name_);

    params = params_;
    if (params_ > 0) {
        types = new char*[params_];
        for (int i = 0; i < params_; ++i) {
            types[i] = new char[strlen(types_[i]) + 1];
            strcpy(types[i], types_[i]);
        }
    } else {
        types = nullptr;
    }

    return_type = new char[strlen(return_type_) + 1];
    strcpy(return_type, return_type_);
}

Function::Function(const Function& other) {
    name = new char[strlen(other.name) + 1];
    strcpy(name, other.name);

    params = other.params;
    if (other.params > 0) {
        types = new char*[other.params];
        for (int i = 0; i < other.params; ++i) {
            types[i] = new char[strlen(other.types[i]) + 1];
            strcpy(types[i], other.types[i]);
        }
    } else {
        types = nullptr;
    }

    return_type = new char[strlen(other.return_type) + 1];
    strcpy(return_type, other.return_type);
}

Function::~Function() {
    delete[] name;
    if (types != nullptr) {
        for (int i = 0; i < params; ++i) {
            delete[] types[i];
        }
        delete[] types;
    }
    delete[] return_type;
}

    //оператор присваивания

Function& Function::operator=(const Function& other) {
    if (this != &other) {
        delete[] name;
        if (types != nullptr) {
            for (int i = 0; i < params; ++i) {
                delete[] types[i];
            }
            delete[] types;
        }
        delete[] return_type;

        name = new char[strlen(other.name) + 1];
        strcpy(name, other.name);

        params = other.params;
        if (other.params > 0) {
            types = new char*[other.params];
            for (int i = 0; i < other.params; ++i) {
                types[i] = new char[strlen(other.types[i]) + 1];
                strcpy(types[i], other.types[i]);
            }
        } else {
            types = nullptr;
        }

        return_type = new char[strlen(other.return_type) + 1];
        strcpy(return_type, other.return_type);
    }
    return *this;
}


    //методы доступа

    char * Function::get_name()
    {
        return name;
    }

    char ** Function::get_types()
    {
        return types;
    }

    char * Function::get_return_type()
    {
        return return_type;
    }

    int Function::get_params()
    {
        return params;
    }


void Function::set_name(char* name_) {
    delete[] name;
    name = new char[strlen(name_) + 1];
    strcpy(name, name_);
}

void Function::set_types(char** types_, int params_) {
    if (params_ < 0) {
        std::cout << "Incorrect number of parameters." << std::endl;
        return;
    }
    if (types != nullptr) {
        for (int i = 0; i < params; ++i) {
            delete[] types[i];
        }
        delete[] types;
    }
    params = params_;
    if (params_ == 0) {
        types = nullptr;
    } else {
        types = new char*[params_];
        for (int i = 0; i < params_; ++i) {
            types[i] = new char[strlen(types_[i]) + 1];
            strcpy(types[i], types_[i]);
        }
    }
}

void Function::set_return_type(char* return_type_) {
    delete[] return_type;
    return_type = new char[strlen(return_type_) + 1];
    strcpy(return_type, return_type_);
}




    //метод ввода с консоли (на всякий случай)


void Function::console_input() {
    // Освобождаем старую память, если она была выделена
    delete[] name;
    delete[] return_type;
    if (types != nullptr) {
        for (int i = 0; i < params; ++i) {
            delete[] types[i];
        }
        delete[] types;
    }

    // Ввод имени функции
    char buffer[256];
    std::cout << "Function name: ";
    std::cin >> buffer;
    name = new char[strlen(buffer) + 1];
    strcpy(name, buffer);

    // Ввод типа возвращаемого значения
    std::cout << "Return type: ";
    std::cin >> buffer;
    return_type = new char[strlen(buffer) + 1];
    strcpy(return_type, buffer);

    // Ввод количества параметров
    std::cout << "Number of parameters: ";
    std::cin >> params;

    if (params == 0) {
        types = nullptr;
        return;
    }

    // Выделяем память под массив типов
    types = new char*[params];
    for (int i = 0; i < params; ++i) {
        std::cout << "Input parameter type " << i + 1 << ": ";
        std::cin >> buffer;
        types[i] = new char[strlen(buffer) + 1];
        strcpy(types[i], buffer);
    }
}


    void Function::print()
    {
        std::cout<< "Funciton name: "<< name << std::endl;
        std::cout<< "Return type: " << return_type<< std::endl;
        if ( (params == 0) || (types == nullptr) )
        {
            std::cout << "Zero parameters." << std::endl;
            return;
        }
        std::cout<< "Number of parameters: " << params << std::endl;

        for (int i=1; i<= params; i++)
        {
            std::cout << "Parameter type " << i << ": " << types[i-1] << std::endl;
        }
        return;

    }
    //метод вывода (на всякий случай)






char * Function::types_to_line() {
    char * my_line = new char;
    my_line[0] = '\0'; // Инициализируем пустой строкой
    for (int i = 0; i < params - 1; i++) {
        strcat(my_line, types[i]);
        strcat(my_line, ", ");
    }
    if (params > 0) {
        strcat(my_line, types[params-1]);
    }
    return my_line;
}


