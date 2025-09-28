CC = gcc
CFLAGS = -Wall -Wextra -pedantic -std=c17 -D_GNU_SOURCE
SRC = shelly.c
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
