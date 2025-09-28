CC = gcc
CFLAGS = -Wall -Wextra -pedantic -std=c17 -D_GNU_SOURCE
SRC = shelly.c file_loc.c
TARGET = shelly

all:
	@$(CC) $(CFLAGS) $(SRC) -o $(TARGET)

debug:
	@$(CC) -DDEBUG $(CFLAGS) $(SRC) -o $(TARGET)

run:
	@./$(TARGET)

clean:
	rm -f $(TARGET)

.PHONY: all debug run clean
