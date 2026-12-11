#pragma once

#define MAX_STR_LEN 255
#define strdup myStrDup

char*	myGets(char* buffer, int size);

char* 	myStrDup(const char* str);

float	getPositiveFloat(const char* msg);
int		getPositiveInt(const char* msg);

