#pragma once
#include "Product.h"

typedef struct
{
	Product product;
    int numOfProduct;
}ShoppingItem;

void			printItem(const ShoppingItem* pItem);
ShoppingItem*	createItem(const char* barcode, float price, int count);
