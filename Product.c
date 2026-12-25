#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <time.h>
#include "Product.h"
#include "General.h"
#include "Supermarket.h"

static const char* productType[eNum] = { "SH", "FZ", "FR", "FV" };

void	initProduct(Product* pProduct)
{
    if (pProduct == NULL){
        return;
    }
    char name[MAX_CHAR_LET];
    createName(name, sizeof(name));
    strcpy(pProduct->name, name);

    char barcode[MAX_BARCODE_LEN];
    createBarcode(barcode);
    strcpy(pProduct->barcode, barcode);

    pProduct->price = getPositiveFloat("Enter the price of the product: ");

    pProduct->count = getPositiveInt("Enter the amount of the product:");

    char date[MAX_DATE_LEN];
    generateDate(date);
    strcpy(pProduct->date, date);
}

void createName(char* name, int size){
    if (name == NULL || size <= 0){
        return;
    }
    do {
        printf("Enter a product name: ");
        myGets(name, size);
        if (strlen(name) >= MAX_NAME_LEN) {
            printf("Name is too long (max %d characters). Try again.\n", MAX_NAME_LEN-1);
        }
    } while(strlen(name) >= MAX_NAME_LEN);
}

void createBarcode(char* barcode){
    do {
        if(!generateBarcode(barcode)){
            return;
        }
        if (strlen(barcode) != MAX_BARCODE_LEN - 1){
             printf("Barcode is too long (max %d characters). Try again.\n", MAX_BARCODE_LEN);
        }
    }while(strlen(barcode) != MAX_BARCODE_LEN - 1);
}

int generateBarcode(char* barcode){
    if (barcode == NULL){
        return 0;
    }
    char t[3];
    int checkType;
    int matchedIndex = -1;
    do {
        checkType = 0;
        matchedIndex = -1;
        printf("Enter the type of the product (two letters) - SH - Shelf, FZ - Frozen, FR - Fridge, FV - FruitVegetable\n");
        if(scanf("%2s", t) != 1) {
            return 0;
        }
        if (strlen(t) != 2){
            printf("the product type must contain two letters\n");
        }
        for (int i = 0; i < eNum; i++){
            if (strcmp(t, productType[i]) == 0){
                checkType = 1;
                matchedIndex = i;
                break;
            }
        }
    } while (strlen(t) != 2 || !checkType);

    int num = rand() % (99999 - 10000 + 1) + 10000;
    snprintf(barcode, MAX_BARCODE_LEN, "%s%d", productType[matchedIndex], num);
    return 1;
}

void generateDate(char* dateProduct){
    struct tm date = {0};
    int year =  rand() % (2028 - 2027 + 1) + 2027;
    int month = rand() % 12 + 1;
    int day = rand() % 31 + 1;
    date.tm_year = year - 1900;
    date.tm_mon = month - 1;
    date.tm_mday = day;
    date.tm_isdst = -1;

    mktime(&date);
    char str[MAX_DATE_LEN];
    strftime(str, sizeof(str), "%d/%m/%Y", &date);
    strcpy(dateProduct, str);
}

void	printProduct(const Product* pProduct)
{
	if (pProduct == NULL){
        return;
    }
    printf("Name: %s | Barcode: %s | Price: %.2f | Amount: %d | Date: %s\n",
        pProduct->name,
        pProduct->barcode,
        pProduct->price,
        pProduct->count,
        pProduct->date);
}



void	freeProduct(Product* pProduct)
{
    if (pProduct == NULL) {
        return;
    }
	free(pProduct);
}