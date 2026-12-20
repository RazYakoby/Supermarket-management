#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include  "ShoppingItem.h"


void	printItem(const ShoppingItem* pItem)
{
    if (pItem == NULL){
        return;
    }

	for (int i = 0; i < pItem->count; i++){
        printf("barcode: %s\nprice: %f\ncount: %d\n", pItem->barcode, pItem->price, pItem->count);
    }
}

ShoppingItem*	createItem(const char* barcode, float price, int count)
{
    if (barcode == NULL || price <= 0.0f || count <= 0){
        return NULL;
    }

    ShoppingItem* temp = (ShoppingItem*)malloc(sizeof(ShoppingItem));

    if (temp == NULL){
        return NULL;
    }

    temp->barcode = barcode;
    temp->price = price;
    temp->count = count;

    return temp;
}