#ifndef FILTER_H
#define FILTER_H

#include "product.h"

void filter_by_category(const Product* products, int count, const char* category);
void filter_by_price(const Product* products, int count, double min_price);
void filter_menu(const Product* products, int count);

#endif
