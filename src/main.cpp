#include <iostream>
#include "constants.h"
#include "product.h"
#include "file_reader.h"
#include "filter.h"
#include "sort.h"

using namespace std;

void display_header() {
    cout << "\n╔════════════════════════════════════════════════════╗" << endl;
    cout << "║         КАТАЛОГ ТОВАРОВ - ВАРИАНТ 10              ║" << endl;
    cout << "║         Система контроля версий Git               ║" << endl;
    cout << "║         Автор: Студент Linux                      ║" << endl;
    cout << "║         Группа: ПИ-202                            ║" << endl;
    cout << "╚════════════════════════════════════════════════════╝" << endl;
}

void display_main_menu() {
    cout << "\n=== ГЛАВНОЕ МЕНЮ ===" << endl;
    cout << "1. Показать все товары" << endl;
    cout << "2. Фильтрация товаров" << endl;
    cout << "3. Сортировка товаров" << endl;
    cout << "4. О программе" << endl;
    cout << "5. Выход" << endl;
    cout << "Выберите опцию: ";
}

void about_program() {
    cout << "\n=== О ПРОГРАММЕ ===" << endl;
    cout << "Программа 'Каталог товаров'" << endl;
    cout << "Вариант 10 лабораторной работы №8" << endl;
    cout << endl;
    cout << "Функции:" << endl;
    cout << "• Чтение данных из файла" << endl;
    cout << "• Фильтрация по категории и цене" << endl;
    cout << "• Сортировка двумя методами" << endl;
    cout << endl;
    cout << "Методы сортировки:" << endl;
    cout << "1. Сортировка выбором" << endl;
    cout << "2. Сортировка слиянием" << endl;
    cout << endl;
    cout << "Критерии сортировки:" << endl;
    cout << "1. По убыванию количества" << endl;
    cout << "2. По категории и цене" << endl;
}

int main() {
    display_header();
    
    // Загрузка данных
    Product products[MAX_PRODUCTS];
    int product_count = read_products_from_file(DATA_FILE, products, MAX_PRODUCTS);
    
    if (product_count == 0) {
        cerr << "Ошибка: не удалось загрузить данные." << endl;
        return 1;
    }
    
    // Главный цикл программы
    int choice;
    do {
        display_main_menu();
        cin >> choice;
        
        switch (choice) {
            case 1:
                print_all_products(products, product_count);
                break;
            case 2:
                filter_menu(products, product_count);
                break;
            case 3:
                sort_menu(products, product_count);
                break;
            case 4:
                about_program();
                break;
            case 5:
                cout << "\nВыход из программы. До свидания!" << endl;
                break;
            default:
                cout << "Неверный выбор. Попробуйте снова." << endl;
        }
        
    } while (choice != 5);
    
    return 0;
}
