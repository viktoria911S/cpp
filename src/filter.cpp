#include "filter.h"
#include "constants.h"
#include <iostream>
#include <iomanip>

using namespace std;

void filter_by_category(const Product* products, int count, const char* category) {
    cout << "\n=== ТОВАРЫ В КАТЕГОРИИ: " << category << " ===" << endl;
    cout << string(60, '-') << endl;
    
    bool found = false;
    for (int i = 0; i < count; i++) {
        if (strcmp(products[i].category, category) == 0) {
            cout << "✓ ";
            print_product(&products[i]);
            found = true;
        }
    }
    
    if (!found) {
        cout << "Товаров в категории '" << category << "' не найдено." << endl;
    }
    cout << string(60, '-') << endl;
}

void filter_by_price(const Product* products, int count, double min_price) {
    cout << "\n=== ТОВАРЫ ДОРОЖЕ " << min_price << " РУБ. ===" << endl;
    cout << string(60, '-') << endl;
    
    bool found = false;
    for (int i = 0; i < count; i++) {
        if (products[i].price > min_price) {
            cout << "💰 ";
            print_product(&products[i]);
            found = true;
        }
    }
    
    if (!found) {
        cout << "Товаров дороже " << min_price << " руб. не найдено." << endl;
    }
    cout << string(60, '-') << endl;
}

void filter_menu(const Product* products, int count) {
    int choice;
    
    do {
        cout << "\n=== ФИЛЬТРАЦИЯ ТОВАРОВ ===" << endl;
        cout << "1. Показать промтовары" << endl;
        cout << "2. Показать товары дороже 100 руб." << endl;
        cout << "3. Назад в главное меню" << endl;
        cout << "Выберите опцию: ";
        cin >> choice;
        
        switch (choice) {
            case 1:
                filter_by_category(products, count, PROM_CATEGORY);
                break;
            case 2:
                filter_by_price(products, count, MIN_PRICE_FILTER);
                break;
            case 3:
                cout << "Возврат в главное меню..." << endl;
                break;
            default:
                cout << "Неверный выбор. Попробуйте снова." << endl;
        }
    } while (choice != 3);
}
