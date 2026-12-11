#pragma once
#include "ShoppingItem.h"

typedef struct
{
	ShoppingItem** shoppingItem;
    int numOfItems;
}ShoppingCart;


void			initCart(ShoppingCart* pCart);
float			printShoppingCart(const ShoppingCart* pCart);
void			freeShoppingCart(ShoppingCart* pCart);