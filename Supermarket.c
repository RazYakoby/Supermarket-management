#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "Supermarket.h"
#include "Product.h"
#include "Customer.h"
#include "General.h"
#include "ShoppingCart.h"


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
