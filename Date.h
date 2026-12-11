#pragma once

#define MIN_YEAR 2026
#define MAX_YEAR 2040

typedef struct
{
	int day;
    int month;
    int year;
}Date;

int		isValidDate(int day, int month, int year);
int		initDate(Date* pDate);
void	printDate(const Date* pDate);
