#pragma once

#define MAX_NAME_LEN 21
#define MAX_BARCODE_LEN 8
#define MAX_CHAR_LET 255
#define MAX_DATE_LEN 20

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
    char date[MAX_DATE_LEN];
}Product;

void			initProduct(Product* pProduct);
void			printProduct(const Product* pProduct);
void            createName(char* name, int size);
void            createBarcode(char* barcode);
int             generateBarcode(char* barcode);
void            generateDate(char* dateProduct);
void			freeProduct(Product* pProduct);
