#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include "Date.h"
#include "General.h"

#define DATE_LEN 9

int isValidDate(int day, int month, int year)
{
	int days[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    return year >= MIN_YEAR && year <= MAX_YEAR && month >= 1 && month <= 12 && day >= 1 && day <= days[month-1];
}

int initDate(Date* pDate)
{
    char date[DATE_LEN];
    int day, month, year, ok;

	do{
        printf("Enter a date:");
        fgets(date, sizeof(date), stdin);
        date[strcspn(date, "\n")] = '\0';

        int allDigits = (strlen(date) == DATE_LEN - 1);
        for (int i = 0; i < DATE_LEN - 1 && allDigits; i++) {
            if (!isdigit((unsigned char)date[i])) {
                allDigits = 0;
            }
        }
        
        ok = (allDigits && sscanf(date, "%2d%2d%4d", &day, &month, &year) == 3 && isValidDate(day, month, year));

    }while(!ok);
    pDate->day = day;
    pDate->month = month;
    pDate->year = year;
    return 1;
}

void printDate(const Date* pDate)
{
	printf("%02d/%02d/%04d\n", pDate->day, pDate->month, pDate->year);
}