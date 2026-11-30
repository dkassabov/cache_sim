GCC 	= gcc
C_FLAGS = -g -Wall -pedantic -std=c99
SRC 	= cache.c
BIN		= cache 

.SILENT:

.PHONY: all

all:
$(GCC) $(C_FLAGS) $(SRC) -o $(BIN)
