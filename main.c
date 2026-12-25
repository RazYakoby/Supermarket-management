#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "main.h"
#include "General.h"
#include "Supermarket.h"

int main()
{
	SuperMarket	market;

	srand((unsigned int)time(NULL));

	if (!initSuperMarket(&market))
	{
		printf("error init Super Market");
		return 0;
	}

	int option;
	int stop = 0;
	
	do
	{
		option = menu();
		switch (option)
		{
		case eShowSuperMarket:
			printSuperMarket(&market);

			break;

		case eAddProduct:
			if (!addProduct(&market)) {
        		printf("Error adding product\n");
			}

			break;

		case eAddCustomer:
			if (!addCustomer(&market)){
				printf("Error adding customer\n");
			}


			break;

		case eCustomerDoShopping:
			doShopping(&market);



			break;

		case ePrintCart:
			char id[ID_MAX_LEN];
			printf("Enter customer's id: \n");
			scanf("%s", id);
			Customer* customer = getCustomerByID(&market, id);
			if (customer == NULL){
				printf("Customer not found.\n");
				break;
			}
			if (customer->shoppingCart->shoppingItem == NULL || customer->shoppingCart->numOfItems == 0){
				printf("Shopping cart is empty.\n");
				break;
			}
			ShoppingCart* shoppingCart = customer->shoppingCart;

			float totalPrice = printShoppingCart(shoppingCart);
			printf("Your total price is: %.2f\n", totalPrice);

			break;

		case eCustomerManageShoppingCart:
			manageCart(&market);


			break;

		case ePrintProductByType:
			printProductByType(&market);


			break;

		case EXIT:
			printf("Bye bye\n");
			stop = 1;
			break;

		default:
			printf("Wrong option\n");
			break;
		}
	} while (!stop);


	freeMarket(&market);
	
	return 1;
}

int menu()
{
	int option;
	printf("\n");
	printf("Please choose one of the following options\n");
	for(int i = 0 ; i < eNofOptions ; i++)
		printf("%d - %s\n",i, menuStrings[i]);
	printf("%d - Quit\n", EXIT);
	scanf("%d", &option);
	//clean buffer
	char tav;
	scanf("%c", &tav);
	return option;
}

