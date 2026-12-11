#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include "General.h"

char* myGets(char* buffer, int size)
{
	char* ok;
	size_t len;
	if (buffer != NULL && size > 0)
	{
		do
		{
			ok = fgets(buffer, size, stdin);
			if (!ok)
				return NULL;
			while (len = strlen(buffer))
			{
				if (iscntrl(buffer[len - 1]))
					buffer[len - 1] = '\0';
				else
					break;
			}
		} while (strlen(buffer) < 1);
		return buffer;
	}
	return NULL;
}

char* myStrDup(const char* str)
{
	size_t len = strlen(str);
	char* newStr = (char*)malloc((len + 1) * sizeof(char));
	if (newStr)
		strcpy(newStr, str);
	return newStr;
}

float getPositiveFloat(const char* msg)
{
	float val;

	do {
		puts(msg);
		scanf("%f", &val);
	} while (val < 0);

	return val;
}

int	getPositiveInt(const char* msg)
{
	int val;

	do {
		puts(msg);
		scanf("%d", &val);
	} while (val < 0);

	return val;
}


