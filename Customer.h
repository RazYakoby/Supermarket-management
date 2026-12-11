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
void	printCustomer(const Customer* pCustomer);
void	freeCustomer(Customer* pCust);
int checkID(char* id);



