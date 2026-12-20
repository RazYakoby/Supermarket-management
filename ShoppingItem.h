#pragma once
#include "Product.h"

typedef struct
{
    char* barcode;
    float price;
    int count;
}ShoppingItem;

void			printItem(const ShoppingItem* pItem);
ShoppingItem*	createItem(const char* barcode, float price, int count);