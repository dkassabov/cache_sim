CC 		= gcc
C_FLAGS = -g -Wall -pedantic -std=c99
SRC 	= cache.c
BIN		= cache 
MATH	= -lm

.SILENT:

.PHONY: all

all:
	$(CC) $(C_FLAGS) $(SRC) -o $(BIN) $(MATH)
