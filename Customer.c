#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "Customer.h"
#include "General.h"

int	initCustomer(Customer* pCustomer)
{
    if (pCustomer == NULL){
        return 0;
    }

    pCustomer->shoppingCart = NULL;
    pCustomer->name = NULL;
    pCustomer->id[0] = '\0';

    char* firstName = NULL;
    char* lastName = NULL;
    char temp[MAX_STR_LEN];
    char idTemp[ID_MAX_LEN];
    //initCart(pCustomer->shoppingCart);

    do {
        printf("Enter your ID: ");
        myGets(idTemp, sizeof(idTemp));
    }while (!isValidID(idTemp));
    
    sprintf(pCustomer->id, idTemp);

    printf("Enter first name: ");
    myGets(temp, sizeof(temp));
    firstName = (char*)malloc((strlen(temp) + 1) * sizeof(char));
    if (firstName == NULL){
        return 0;
    }
    strcpy(firstName, temp);
    printf("Enter last name: ");
    myGets(temp, sizeof(temp));
    lastName = (char*)malloc((strlen(temp) + 1) * sizeof(char));
    if (lastName == NULL){
        free(firstName);
        return 0;
    }
    strcpy(lastName, temp);
    firstName[0] = (char)toupper((unsigned char)firstName[0]);
    lastName[0] = toupper((unsigned char)lastName[0]);

    pCustomer->name = (char*)malloc((strlen(firstName) + strlen(lastName) + 2) * sizeof(char));
    if(pCustomer->name == NULL){
        free(firstName);
        free(lastName);
        return 0;
    }
    sprintf(pCustomer->name, "%s %s", firstName, lastName);

    free(firstName);
    free(lastName);

    return 1;
}

int isValidID(const char* id){
    if (id == NULL){
        return 0;
    }
    if (strlen(id) != ID_MAX_LEN-1){
        return 0;
    }
    for (int i = 0; i < ID_MAX_LEN-1; i++){
        if (!isdigit((unsigned char)id[i])){
            return 0;
        }
    }
    return 1;
}

void printCustomer(const Customer* pCustomer)
{
	printf("Name: %s\n", pCustomer->name);
    printf("ID: %s\n", pCustomer->id);
    if(pCustomer->shoppingCart != NULL){
        printShoppingCart(pCustomer->shoppingCart);
    }
    else {
        printf("Shopping cart is empty\n");
    }
}

void freeCustomer(Customer* pCust)
{
    if (pCust == NULL){
        return;
    }
	free(pCust->name);
    pCust->name = NULL;
    if (pCust->shoppingCart != NULL){
        freeShoppingCart(pCust->shoppingCart);
        free(pCust->shoppingCart);
        pCust->shoppingCart = NULL;
    }
}