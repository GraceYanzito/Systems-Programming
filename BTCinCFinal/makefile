CC = gcc
CFLAGS = -Wall -Wextra -std=c11 -Iinclude

SRC = src/main.c src/blockchain.c src/sha256.c src/rsa.c src/merkle.c src/list_t.c
OBJ = $(SRC:.c=.o)
TARGET = btc_node

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJ)

clean:
	rm -f $(OBJ) $(TARGET)
