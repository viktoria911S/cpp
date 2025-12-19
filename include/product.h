#ifndef PRODUCT_H
#define PRODUCT_H

typedef struct {
    double price;           // стоимость
    int quantity;           // количество
    char category[50];      // категория
    char name[100];         // название
} Product;

#endif
