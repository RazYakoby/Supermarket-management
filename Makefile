TARGET = prog.exe
CC = gcc
CFLAGS ?= -Wall -Wextra -std=c11
OBJ = Customer.o Date.o General.o Product.o ShoppingCart.o ShoppingItem.o Supermarket.o main.o

$(TARGET): $(OBJ)
	$(CC) $(CFLAGS) $(OBJ) -o $(TARGET)

clean:
	rm -f $(TARGET) $(OBJ)

.PHONY: clean
