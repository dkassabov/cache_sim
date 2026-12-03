CC 			= gcc
C_FLAGS 	= -g -Wall -pedantic -std=c99
SRC 		= cache.c
BIN			= cache
MATH		= -lm
BUILD_DIR	= ./build/

.SILENT:

.PHONY: all

all:
	$(CC) $(C_FLAGS) $(SRC) -o $(BUILD_DIR)$(BIN) $(MATH)

clean:
	rm -f build/*
