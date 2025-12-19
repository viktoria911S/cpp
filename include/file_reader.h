#ifndef FILE_READER_H
#define FILE_READER_H

#include "product.h"

int read_products_from_file(const char* filename, Product* products, int max_count);
void print_product(const Product* product);
void print_all_products(const Product* products, int count);

#endif
