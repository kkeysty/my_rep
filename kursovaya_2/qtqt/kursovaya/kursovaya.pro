# kursovaya.pro
QT       += core gui widgets

TARGET = kursovaya
TEMPLATE = app

# Исходные файлы
SOURCES += main.cpp \
           Function.cpp \
           function_tables.cpp \
           mainwindow.cpp

# Заголовки
HEADERS += Function.h \
            function_tables.h \
            mainwindow.h

# Настройки компилятора (опционально)
CONFIG += c++17
