#include "file_reader.h"
#include <iostream>
#include <fstream>
#include <cstring>
#include <iomanip>

using namespace std;

int read_products_from_file(const char* filename, Product* products, int max_count) {
    ifstream file(filename);
    if (!file.is_open()) {
        cerr << "Ошибка: не удалось открыть файл '" << filename << "'" << endl;
        return 0;
    }
    
    int count = 0;
    while (count < max_count) {
        // Читаем первые три поля
        if (!(file >> products[count].price >> products[count].quantity >> products[count].category)) {
            break;
        }
        
        // Читаем название (может содержать пробелы)
        file.get(); // пропускаем пробел
        file.getline(products[count].name, 100);
        
        // Убираем возможные пробелы в начале названия
        if (products[count].name[0] == ' ') {
            memmove(products[count].name, products[count].name + 1, strlen(products[count].name));
        }
        
        count++;
    }
    
    file.close();
    cout << "Загружено товаров: " << count << endl;
    return count;
}

void print_product(const Product* product) {
    cout << fixed << setprecision(2);
    cout << left << setw(30) << product->name 
         << " | " << setw(15) << product->category
         << " | " << setw(8) << product->price << " руб."
         << " | " << setw(4) << product->quantity << " шт." << endl;
}

void print_all_products(const Product* products, int count) {
    cout << "\n=== ВСЕ ТОВАРЫ ===" << endl;
    cout << string(80, '-') << endl;
    cout << left << setw(30) << "Название" 
         << " | " << setw(15) << "Категория"
         << " | " << setw(8) << "Цена"
         << " | " << setw(4) << "Кол-во" << endl;
    cout << string(80, '-') << endl;
    
    for (int i = 0; i < count; i++) {
        cout << i + 1 << ". ";
        print_product(&products[i]);
    }
    cout << string(80, '-') << endl;
}
