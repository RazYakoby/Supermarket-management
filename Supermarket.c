#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "Supermarket.h"
#include "Product.h"
#include "Customer.h"
#include "General.h"
#include "ShoppingCart.h"

void doShopping(SuperMarket* pMarket){
    char id[ID_MAX_LEN+1];
    int ok;
    Customer* customer;

    do {
        printf("Enter your ID: ");
        scanf("%s", id);
        ok = isregisterCustomer(pMarket, id);
    } while(!ok);

    customer = getCustomerByID(pMarket,id);
    printAllProducts(pMarket);

    int keepShopping = 1;
    char barcode[MAX_BARCODE_LEN+1];
    do
    {
        handleShoppingStep(pMarket, customer, barcode, &keepShopping);
    } while (keepShopping);
}

void handleShoppingStep(SuperMarket* pMarket, Customer* customer, char* barcode, int* keepShopping) {
    Product* product = NULL;
    printf("do you want continue shopping 0-no, 1-yes");
    scanf("%d", keepShopping);

    if (!(*keepShopping)){
        return;
    }

    printf("Enter the barcode of the product: ");
    scanf("%s", barcode);

    product = getProductFromUser(pMarket, barcode);

    if (product == NULL){
        printf("the barcode not found\n");
    }
    else {
        if (product->count <= 0){
            printf("the product is out of stock\n");
            return;
        }
        int n;
        printf("how many do you want? (1-%d) ", product->count);
        scanf("%d", &n);
        if (n > product->count || n <= 0){
            printf("Invalid quantity! Must be between 1 and %d.\n", product->count);
            return;      
        }
        else {
            ShoppingCart* shoppingCart = customer->shoppingCart;
            addItemToShoppingCart(shoppingCart, product, barcode, n);
        }
    }
}

int		initSuperMarket(SuperMarket* pMarket)
{
	
}

void	printSuperMarket(const SuperMarket* pMarket)
{
	
}

int		addProduct(SuperMarket* pMarket)
{
	
}

int		addCustomer(SuperMarket* pMarket)
{
	
}

Customer*   getCustomerByID(SuperMarket* pMarket, const char* id){
    for (int i = 0; i < pMarket->numOfCustomer; i++){
        if (strcmp(pMarket->customer[i].id, id) == 0){
            return &pMarket->customer[i];
        }
    }
    return NULL;
}


int    isregisterCustomer(SuperMarket* pMarket, char* id) {
    if (!checkID(id)){
        return 0;
    }
    for (int i = 0; i < pMarket->numOfCustomer; i++){
        if (strcmp(pMarket->customer[i].id, id) == 0){
            return 1;
        }
    }
    return 0;
}


void	printProductByType(SuperMarket* pMarket)
{
    
}


void	printAllProducts(const SuperMarket* pMarket)
{
	for (int i = 0; i < pMarket->numOfProduct; i++){
        printProduct(pMarket->product[i]);
    }
}

void	printAllCustomers(const SuperMarket* pMarket)
{
    for (int i = 0; i < pMarket->numOfCustomer; i++){
        printCustomer(&pMarket->customer[i]);
    }

}

Product* getProductFromUser(SuperMarket* pMarket, char* barcode)
{
    for (int i = 0; i < pMarket->numOfProduct; i++){
        if (IssameBarcodes(pMarket->product[i]->barcode, barcode) == 1){
            return pMarket->product[i];
        }
    }
    return NULL;
}

int IssameBarcodes(const char* barcode1, const char* barcode2){
    return strcmp(barcode1, barcode2) == 0;
}

void	freeMarket(SuperMarket* pMarket)
{
	
}

void freeProducts(SuperMarket* pMarket)
{

}

void freeCustomers(SuperMarket* pMarket)
{


}
