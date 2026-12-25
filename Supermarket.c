#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "Supermarket.h"
#include "Product.h"
#include "Customer.h"
#include "General.h"
#include "ShoppingCart.h"

static const char* productType[eNum] = { "SH", "FZ", "FR", "FV" };


void doShopping(SuperMarket* pMarket){
    char id[ID_MAX_LEN];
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
            if (shoppingCart == NULL) {
                shoppingCart = (ShoppingCart*)malloc(sizeof(ShoppingCart));
                if (shoppingCart == NULL) {
                    printf("Memory allocation error creating shopping cart\n");
                    return;
                }
                initCart(shoppingCart);
                customer->shoppingCart = shoppingCart;
            }

            addItemToShoppingCart(shoppingCart, product, barcode, n);
            removeTheAmountOfTheProduct(pMarket, product, n);
        }
    }
}

void manageCart(SuperMarket* pMarket){
    char id[ID_MAX_LEN];
    printf("Enter you ID: \n");
    scanf("%s", id);
    Customer* customer = getCustomerByID(pMarket, id);
    if (customer == NULL){
        printf("not register customer\n");
        return;
    }
    if (customer->shoppingCart == NULL || customer->shoppingCart->numOfItems == 0){
        printf("Shopping cart is empty\n");
        return;
    }
    float totalPrice = 0.0f;
    printCustumerCart(pMarket, &totalPrice, customer);
    printf("your total price is: %.2f", totalPrice);
    int choice;
    printf("enter 0 for payment, enter 1 for cancel: \n");
    scanf("%d", &choice);
    if (choice == 1){
        for (int i = 0; i < customer->shoppingCart->numOfItems; i++){
            ShoppingItem* item = customer->shoppingCart->shoppingItem[i];
            if (item != NULL){
                Product* pProduct = getProductFromUser(pMarket, item->barcode);
                if (pProduct != NULL){
                    pProduct->count += item->count;
                }
            }
        }
    }
    freeShoppingCart(customer->shoppingCart);
    free(customer->shoppingCart);
    customer->shoppingCart = NULL;
}

int		initSuperMarket(SuperMarket* pMarket)
{
	if (pMarket == NULL) {
        return 0;
    }

    pMarket->marketName = NULL;
    pMarket->product = NULL;
    pMarket->numOfProduct = 0;
    pMarket->customer = NULL;
    pMarket->numOfCustomer = 0;

    char name[MAX_CHAR_LET];
    printf("Enter supermarket name: ");
    myGets(name, sizeof(name));

    pMarket->marketName = (char*)malloc(strlen(name) + 1);
    if (pMarket->marketName == NULL) {
        return 0;
    }
    strcpy(pMarket->marketName, name);

    return 1;
}

void	printSuperMarket(const SuperMarket* pMarket)
{
    if (pMarket == NULL) {
        return;
    }

    if (pMarket->marketName != NULL) {
        printf("SuperMarket: %s\n", pMarket->marketName);
    }

    printf("Customers (%d):\n", pMarket->numOfCustomer);
    printAllCustomers(pMarket);

    printf("Products (%d):\n", pMarket->numOfProduct);
    printAllProducts(pMarket);
}

int		addProduct(SuperMarket* pMarket)
{
    Product* newProduct = (Product*)malloc(sizeof(Product));
    if(newProduct == NULL){
        return 0;
    }
    initProduct(newProduct);
    while (isBarcodeExists(pMarket, newProduct->barcode)) {
        printf("Barcode already exists, generating a new one...\n");
        if (!generateBarcode(newProduct->barcode)) {
            freeProduct(newProduct);
            free(newProduct);
            return 0;
        }
    }
	Product** temp = (Product**)realloc(pMarket->product, (pMarket->numOfProduct + 1) * sizeof(Product*));
    if (!temp){
        freeProduct(newProduct);
        free(newProduct);
        return 0;
    }
    pMarket->product = temp;
    pMarket->product[pMarket->numOfProduct] = newProduct;
    pMarket->numOfProduct++;
    return 1;
}

int		addCustomer(SuperMarket* pMarket)
{
    if (pMarket == NULL){
        return 0;
    }
    Customer* temp = (Customer*)realloc(pMarket->customer, (pMarket->numOfCustomer + 1) * sizeof(Customer));
    if (!temp){
        freeCustomers(pMarket);
        freeCustomer(temp);
        return 0;
    }
    pMarket->customer = temp;
    if (!initCustomer(&pMarket->customer[pMarket->numOfCustomer])){
        return 0;
    }
    pMarket->numOfCustomer++;
    return 1;
}

Customer*   getCustomerByID(SuperMarket* pMarket, const char* id){
    if (pMarket == NULL || pMarket->customer == NULL || id == NULL) {
        return NULL;
    }
    for (int i = 0; i < pMarket->numOfCustomer; i++){
        if (strcmp(pMarket->customer[i].id, id) == 0){
            return &pMarket->customer[i];
        }
    }
    return NULL;
}


int    isregisterCustomer(SuperMarket* pMarket, char* id) {
    if (pMarket == NULL || id == NULL || !isValidID(id)) {
        return 0;
    }
    if (!isValidID(id)){
        return 0;
    }
    for (int i = 0; i < pMarket->numOfCustomer; i++){
        if (strcmp(pMarket->customer[i].id, id) == 0){
            return 1;
        }
    }
    return 0;
}


int isBarcodeExists(SuperMarket* pMarket, char* barcode)
{
    if (pMarket == NULL || barcode == NULL || pMarket->numOfProduct == 0) {
        return 0;
    }
    for (int i = 0; i < pMarket->numOfProduct; i++) {
        if (pMarket->product[i] != NULL &&
            strcmp(pMarket->product[i]->barcode, barcode) == 0) {
            return 1;
        }
    }
    return 0;
}

void removeTheAmountOfTheProduct(SuperMarket* pMarket, Product* pProduct, int amount)
{
    if (pMarket == NULL || pProduct == NULL || pMarket->product == NULL || amount <= 0) {
        return;
    }

    for (int i = 0; i < pMarket->numOfProduct; i++) {
        if (pMarket->product[i] != NULL &&
            IssameBarcodes(pMarket->product[i]->barcode, pProduct->barcode)) {
            if (pMarket->product[i]->count >= amount) {
                pMarket->product[i]->count -= amount;
            }
            return;
        }
    }
}



void	printProductByType(SuperMarket* pMarket)
{
    if (pMarket == NULL || pMarket->product == NULL || pMarket->numOfProduct == 0) {
        printf("No products in market.\n");
        return;
    }
    char t[3];
    printf("Enter the type of the product (two letters) - SH - Shelf, FZ - Frozen, FR - Fridge, FV - FruitVegetable\n");
    if(scanf("%2s", t) != 1) {
        return;
    }
    if (strlen(t) != 2){
        printf("the product type must contain two letters\n");
    }
    char temp[3];
    temp[2] = '\0';

    for (int i = 0; i < pMarket->numOfProduct; i++){
        strncpy(temp, pMarket->product[i]->barcode, (sizeof t) - 1);
        if (pMarket->product[i]->count != 0 && strcmp(t, temp) == 0){
            printProduct(pMarket->product[i]);
        }
    }
}


void	printAllProducts(const SuperMarket* pMarket)
{
    if (pMarket == NULL || pMarket->product == NULL) {
        return;
    }
	for (int i = 0; i < pMarket->numOfProduct; i++){
        if (pMarket->product[i] != NULL && pMarket->product[i]->count != 0){
            printProduct(pMarket->product[i]);
        }
    }
}

void	printAllCustomers(const SuperMarket* pMarket)
{
    for (int i = 0; i < pMarket->numOfCustomer; i++){
        printCustomer(&pMarket->customer[i]);
    }

}

void    printCustumerCart(const SuperMarket* pMarket, float* total, Customer* customer)
{
    if (customer == NULL || pMarket == NULL){
        printf("not register customer");
        return;
    }
    if (customer->shoppingCart == NULL || customer->shoppingCart->numOfItems == 0){
        printf("Shopping cart is empty\n");
        return;
    }

    float cartTotal = printShoppingCart(customer->shoppingCart);
    if (total != NULL) {
        *total = cartTotal;
    }
}

Product* getProductFromUser(SuperMarket* pMarket, char* barcode)
{
    if (pMarket == NULL || pMarket->product == NULL || barcode == NULL) {
        return NULL;
    }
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
    if (pMarket == NULL){
        return;
    }
    freeCustomers(pMarket);
    freeProducts(pMarket);

    free(pMarket->marketName);
    pMarket->marketName = NULL;
}

void freeProducts(SuperMarket* pMarket)
{
    if (pMarket == NULL){
        return;
    }
    if (pMarket->product != NULL){
        for (int i = 0; i < pMarket->numOfProduct; i++){
            if (pMarket->product[i] != NULL){
                freeProduct(pMarket->product[i]);
                pMarket->product[i] = NULL;
            }
        }
        free(pMarket->product);
        pMarket->product = NULL;
    }
    pMarket->numOfProduct = 0;
}

void freeCustomers(SuperMarket* pMarket)
{
    if (pMarket == NULL){
        return;
    }

    if (pMarket->customer != NULL){
        for (int i = 0; i < pMarket->numOfCustomer; i++){
            freeCustomer(&pMarket->customer[i]);
        }
        free(pMarket->customer);
        pMarket->customer = NULL;
    }
    pMarket->numOfCustomer = 0;
}
