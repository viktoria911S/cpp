#ifndef SORT_H
#define SORT_H

#include "product.h"

// Функции сравнения
int compare_by_quantity_desc(const void* a, const void* b);
int compare_by_category_and_price(const void* a, const void* b);

// Функции сортировки
void selection_sort(Product** products, int n, 
                    int (*compare)(const void*, const void*));
void merge_sort(Product** products, int n,
                int (*compare)(const void*, const void*));

// Вспомогательные функции
void sort_menu(Product* products, int count);

#endif
