#pragma once
#include "ShoppingCart.h"

#define ID_MAX_LEN 10
#define MAX_STR_LEN 255
typedef struct
{
    char id[ID_MAX_LEN];
    char* name;
    ShoppingCart* shoppingCart;
}Customer;

int		initCustomer(Customer* pCustomer);
int     isValidID(const char* id);
void	printCustomer(const Customer* pCustomer);
void	freeCustomer(Customer* pCust);



