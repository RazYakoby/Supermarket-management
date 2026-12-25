#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "ShoppingCart.h"
#include "General.h"
#include "Supermarket.h"

void	initCart(ShoppingCart* pCart)
{
    if (pCart == NULL){
        return;
    }

    pCart->numOfItems = 0;
    pCart->shoppingItem = NULL;
}


float	printShoppingCart(const ShoppingCart* pCart)
{
    if (pCart == NULL || pCart->shoppingItem == NULL){
        return 0.0f;
    }
    float totalPrice = 0.0f;
    for (int i = 0; i < pCart->numOfItems; i++){
        printf("barcode: %s\t price: %f\t amount: %d\t", pCart->shoppingItem[i]->barcode, pCart->shoppingItem[i]->price, pCart->shoppingItem[i]->count);
        totalPrice += (pCart->shoppingItem[i]->count * pCart->shoppingItem[i]->price); 
    }

    return totalPrice;
}

void addItemToShoppingCart(ShoppingCart* pCart, Product* product, const char* barcode, int n)
{
    if (pCart == NULL || barcode == NULL || n <= 0) {
        return;
    }

    int foundProduct = -1;
    if (pCart->shoppingItem != NULL) {
        for (int i = 0; i < pCart->numOfItems; i++) {
            if (pCart->shoppingItem[i] != NULL &&
                IssameBarcodes(pCart->shoppingItem[i]->barcode, barcode)) {
                foundProduct = i;
                break;
            }
        }
    }

    if (foundProduct != -1) {
        pCart->shoppingItem[foundProduct]->count += n;
        return;
    }

    if (product == NULL) {
        return;
    }

    ShoppingItem** tempArr = (ShoppingItem**)realloc(
        pCart->shoppingItem,
        (size_t)(pCart->numOfItems + 1) * sizeof(ShoppingItem*)
    );
    if (tempArr == NULL) {
        printf("Memory allocation error while adding to cart\n");
        return;
    }
    pCart->shoppingItem = tempArr;

    ShoppingItem* newItem = createItem(product->barcode, product->price, n);
    if (newItem == NULL) {
        printf("Memory allocation error while adding to cart\n");
        return;
    }

    pCart->shoppingItem[pCart->numOfItems] = newItem;
    pCart->numOfItems++;
}

void	freeShoppingCart(ShoppingCart* pCart)
{
	if (pCart == NULL){
        return;
    }
    if (pCart->shoppingItem != NULL){
        for (int i = 0; i < pCart->numOfItems; i++){
            free(pCart->shoppingItem[i]);
            pCart->shoppingItem[i] = NULL;
        }
        free(pCart->shoppingItem);
        pCart->shoppingItem = NULL;
    }
    pCart->numOfItems = 0;

}