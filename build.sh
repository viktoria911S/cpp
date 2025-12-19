#!/bin/bash

# Скрипт сборки для Linux

echo "=== Сборка программы Каталог товаров ==="

# Проверка компилятора
if ! command -v g++ &> /dev/null; then
    echo "Ошибка: g++ не установлен."
    echo "Установите: sudo apt install g++"
    exit 1
fi

# Создание папки сборки
mkdir -p build

# Компиляция
echo "Компиляция..."
g++ -std=c++11 -Wall -Wextra -Iinclude \
    src/main.cpp \
    src/file_reader.cpp \
    src/filter.cpp \
    src/sort.cpp \
    -o build/goods_catalog

if [ $? -eq 0 ]; then
    echo "✓ Компиляция успешна"
    
    # Копирование данных
    cp -r data build/
    
    # Запуск
    echo "=== Запуск программы ==="
    cd build && ./goods_catalog
else
    echo "✗ Ошибка компиляции"
    exit 1
fi
