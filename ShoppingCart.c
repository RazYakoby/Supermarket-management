#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "ShoppingCart.h"
#include "General.h"
#include "Supermarket.h"

void	initCart(ShoppingCart* pCart)
{
	


}


float	printShoppingCart(const ShoppingCart* pCart)
{
    int totalPrice = 0;
    for (int i = 0; i < pCart->numOfItems; i++){
        printf("%s: %d", pCart->shoppingItem[i]->product.name, pCart->shoppingItem[i]->product.count);
        totalPrice += (pCart->shoppingItem[i]->product.count * pCart->shoppingItem[i]->product.price); 
    }

    return totalPrice;
}

void            addItemToShoppingCart(ShoppingCart* pCart, Product* product, const char* barcode, int n){
    int foundProduct = -1;
    for (int i = 0; i < pCart->numOfItems; i++){
        if (IssameBarcodes(pCart->shoppingItem[i]->product.barcode, barcode)){
            foundProduct = i;
            break;
        }
    }

    if (foundProduct != -1){
        pCart->shoppingItem[foundProduct]->numOfProduct += n;
        product->count -= n;
    }
    else {
        ShoppingItem** tempArr = (ShoppingItem**)realloc(pCart->shoppingItem, (pCart->numOfItems+1) * sizeof(ShoppingItem*));
        if (tempArr == NULL){
            printf("Memory allocation error while adding to cart\n");
        }
        else {
            pCart->shoppingItem = tempArr;
            ShoppingItem* newItem = (ShoppingItem*)malloc(sizeof(ShoppingItem));
            if (newItem == NULL){
                printf("Memory allocation error while adding to cart\n");
            }
            else {
                newItem->numOfProduct = n;
                newItem->product = *product;
                pCart->shoppingItem[pCart->numOfItems] = newItem;
                pCart->numOfItems++;
                product->count -= n;
            }
        }
    }
}


void	freeShoppingCart(ShoppingCart* pCart)
{
	if (pCart == NULL){
        return;
    }
    for (int i = 0; i < pCart->numOfItems; i++){
        free(pCart->shoppingItem[i]);
    }
    free(pCart->shoppingItem);
    free(pCart);
}