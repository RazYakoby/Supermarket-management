#pragma once
#include "Date.h"

#define MAX_NAME_LEN 21
#define MAX_BARCODE_LEN 8

typedef enum {
    eSH,
    eFZ,
    eFR,
    eFV,
    eNum
}ProductType;

typedef struct
{
    char name[MAX_NAME_LEN];
    char barcode[MAX_BARCODE_LEN];
    ProductType productType;
    float price;
    int count;
    Date date;
}Product;

void			initProduct(Product* pProduct);
void			printProduct(const Product* pProduct);
void			freeProduct(Product* pProduct);
