#include "sort.h"
#include <iostream>
#include <cstring>
#include <cstdlib>

using namespace std;

// 1. Сравнение по убыванию количества
int compare_by_quantity_desc(const void* a, const void* b) {
    const Product* pa = *(const Product**)a;
    const Product* pb = *(const Product**)b;
    return pb->quantity - pa->quantity;  // Для сортировки по убыванию
}

// 2. Сравнение по категории (возрастание), затем по цене (убывание)
int compare_by_category_and_price(const void* a, const void* b) {
    const Product* pa = *(const Product**)a;
    const Product* pb = *(const Product**)b;
    
    // Сначала сравниваем категории
    int cat_cmp = strcmp(pa->category, pb->category);
    if (cat_cmp != 0) {
        return cat_cmp;  // Возрастание категории
    }
    
    // Если категории одинаковые, сравниваем по цене (убывание)
    if (pb->price > pa->price) return 1;
    if (pb->price < pa->price) return -1;
    return 0;
}

// Сортировка выбором
void selection_sort(Product** products, int n, 
                    int (*compare)(const void*, const void*)) {
    for (int i = 0; i < n - 1; i++) {
        int min_idx = i;
        for (int j = i + 1; j < n; j++) {
            if (compare(&products[j], &products[min_idx]) < 0) {
                min_idx = j;
            }
        }
        if (min_idx != i) {
            Product* temp = products[i];
            products[i] = products[min_idx];
            products[min_idx] = temp;
        }
    }
}

// Вспомогательная функция для сортировки слиянием
void merge(Product** arr, int l, int m, int r,
           int (*compare)(const void*, const void*)) {
    int n1 = m - l + 1;
    int n2 = r - m;
    
    // Создаем временные массивы
    Product** left = new Product*[n1];
    Product** right = new Product*[n2];
    
    // Копируем данные
    for (int i = 0; i < n1; i++)
        left[i] = arr[l + i];
    for (int i = 0; i < n2; i++)
        right[i] = arr[m + 1 + i];
    
    // Слияние
    int i = 0, j = 0, k = l;
    while (i < n1 && j < n2) {
        if (compare(&left[i], &right[j]) <= 0) {
            arr[k] = left[i];
            i++;
        } else {
            arr[k] = right[j];
            j++;
        }
        k++;
    }
    
    // Копируем оставшиеся элементы
    while (i < n1) {
        arr[k] = left[i];
        i++;
        k++;
    }
    
    while (j < n2) {
        arr[k] = right[j];
        j++;
        k++;
    }
    
    // Освобождаем память
    delete[] left;
    delete[] right;
}

// Рекурсивная сортировка слиянием
void merge_sort_recursive(Product** arr, int l, int r,
                          int (*compare)(const void*, const void*)) {
    if (l < r) {
        int m = l + (r - l) / 2;
        
        merge_sort_recursive(arr, l, m, compare);
        merge_sort_recursive(arr, m + 1, r, compare);
        merge(arr, l, m, r, compare);
    }
}

// Интерфейсная функция сортировки слиянием
void merge_sort(Product** products, int n,
                int (*compare)(const void*, const void*)) {
    merge_sort_recursive(products, 0, n - 1, compare);
}

// Меню сортировки
void sort_menu(Product* products, int count) {
    if (count == 0) {
        cout << "Нет данных для сортировки." << endl;
        return;
    }
    
    // Создаем массив указателей для сортировки
    Product** product_ptrs = new Product*[count];
    for (int i = 0; i < count; i++) {
        product_ptrs[i] = &products[i];
    }
    
    int method_choice, criterion_choice;
    
    do {
        cout << "\n=== СОРТИРОВКА ТОВАРОВ ===" << endl;
        cout << "Выберите метод сортировки:" << endl;
        cout << "1. Сортировка выбором" << endl;
        cout << "2. Сортировка слиянием" << endl;
        cout << "3. Назад в главное меню" << endl;
        cout << "Ваш выбор: ";
        cin >> method_choice;
        
        if (method_choice == 3) {
            break;
        }
        
        if (method_choice != 1 && method_choice != 2) {
            cout << "Неверный выбор метода!" << endl;
            continue;
        }
        
        cout << "\nВыберите критерий сортировки:" << endl;
        cout << "1. По убыванию количества" << endl;
        cout << "2. По категории (возр.), затем по цене (убыв.)" << endl;
        cout << "3. Отмена" << endl;
        cout << "Ваш выбор: ";
        cin >> criterion_choice;
        
        if (criterion_choice == 3) {
            continue;
        }
        
        if (criterion_choice != 1 && criterion_choice != 2) {
            cout << "Неверный выбор критерия!" << endl;
            continue;
        }
        
        // Выбираем функцию сравнения
        int (*compare_func)(const void*, const void*);
        if (criterion_choice == 1) {
            compare_func = compare_by_quantity_desc;
        } else {
            compare_func = compare_by_category_and_price;
        }
        
        // Выполняем сортировку
        cout << "\nСортировка..." << endl;
        if (method_choice == 1) {
            selection_sort(product_ptrs, count, compare_func);
            cout << "✓ Выполнена сортировка выбором" << endl;
        } else {
            merge_sort(product_ptrs, count, compare_func);
            cout << "✓ Выполнена сортировка слиянием" << endl;
        }
        
        // Выводим результат
        cout << "\n=== РЕЗУЛЬТАТ СОРТИРОВКИ ===" << endl;
        cout << string(80, '-') << endl;
        for (int i = 0; i < count; i++) {
            cout << i + 1 << ". ";
            print_product(product_ptrs[i]);
        }
        cout << string(80, '-') << endl;
        
    } while (true);
    
    delete[] product_ptrs;
}
