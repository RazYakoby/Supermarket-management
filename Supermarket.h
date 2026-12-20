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


void        doShopping(SuperMarket* pMarket);
void        handleShoppingStep(SuperMarket* pMarket, Customer* customer, char* barcode, int* keepShopping);
int			initSuperMarket(SuperMarket* pMarket);
void		printSuperMarket(const SuperMarket* pMarket);
int			addProduct(SuperMarket* pMarket);
int			addCustomer(SuperMarket* pMarket);
Customer*   getCustomerByID(SuperMarket* pMarket, const char* id);
int         isregisterCustomer(SuperMarket* pMarket, char* id);
int         isBarcodeExists(SuperMarket* pMarket, char* barcode);
void        manageCart(SuperMarket* pMarket);

void		printProductByType(SuperMarket* pMarket);
void		printAllProducts(const SuperMarket* pMarket);
void		printAllCustomers(const SuperMarket* pMarket);
void        printCustumerCart(const SuperMarket* pMarket, float* total, Customer* customer);
void        removeTheAmountOfTheProduct(SuperMarket* pMarket, Product* pProduct, int amount);


Product*	getProductFromUser(SuperMarket* pMarket, char* barcode);
int         IssameBarcodes(const char* barcode1, const char* barcode2);

void		freeMarket(SuperMarket* pMarket);
void		freeProducts(SuperMarket* pMarket);
void		freeCustomers(SuperMarket* pMarket);

