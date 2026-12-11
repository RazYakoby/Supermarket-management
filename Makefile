CC := gcc
CFLAGS := -std=c11 -Wall -Wextra -pedantic
RM := rm -f

ifeq ($(OS),Windows_NT)
TARGET := prog.exe
else
TARGET := prog
endif

SOURCES := $(wildcard *.c)
OBJECTS := $(SOURCES:.c=.o)
DEPENDENCIES := $(SOURCES:.c=.d)

.PHONY: all clean

all: $(TARGET)

$(TARGET): $(OBJECTS)
	$(CC) $(CFLAGS) $^ -o $@

%.o: %.c
	$(CC) $(CFLAGS) -MMD -MP -c $< -o $@

-include $(DEPENDENCIES)

clean:
	$(RM) $(TARGET) $(OBJECTS) $(DEPENDENCIES)