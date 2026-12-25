#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include  "ShoppingItem.h"


void	printItem(const ShoppingItem* pItem)
{
    if (pItem == NULL){
        return;
    }

    printf("barcode: %s\nprice: %.2f\ncount: %d\n",
           pItem->barcode ? pItem->barcode : "",
           pItem->price,
           pItem->count);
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

    temp->barcode = (char*)malloc(strlen(barcode) + 1);
    if (temp->barcode == NULL) {
        free(temp);
        return NULL;
    }
    strcpy(temp->barcode, barcode);
    temp->price = price;
    temp->count = count;

    return temp;
}