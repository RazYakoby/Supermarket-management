#pragma once
#include "Customer.h"
#include "Product.h"
#include "ShoppingCart.h"

typedef struct
{
	char* marketName;
    Customer* customer; 
    int numOfCustomer;
    Product** product;
    int numOfProduct;
}SuperMarket;


int			initSuperMarket(SuperMarket* pMarket);
void		printSuperMarket(const SuperMarket* pMarket);
int			addProduct(SuperMarket* pMarket);
int			addCustomer(SuperMarket* pMarket);

void		printProductByType(SuperMarket* pMarket);
void		printAllProducts(const SuperMarket* pMarket);
void		printAllCustomers(const SuperMarket* pMarket);

Product*	getProductFromUser(SuperMarket* pMarket, char* barcode);
int         IssameBarcodes(const char* barcode1, const char* barcode2);

void		freeMarket(SuperMarket* pMarket);
void		freeProducts(SuperMarket* pMarket);
void		freeCustomers(SuperMarket* pMarket);

