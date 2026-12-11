#pragma once
#include "ShoppingItem.h"

typedef struct
{
	ShoppingItem** shoppingItem;
    int numOfItems;
}ShoppingCart;


void			initCart(ShoppingCart* pCart);
float			printShoppingCart(const ShoppingCart* pCart);
void            addItemToShoppingCart(ShoppingCart* pCart, Product* product, const char* barcode, int n);
void			freeShoppingCart(ShoppingCart* pCart);