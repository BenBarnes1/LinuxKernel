CC = gcc
CFLAGS = -Wall -Wextra -std=c99 -g
LDFLAGS = -lrt -lpthread
SRC = src
BIN = bin

all: server client test

server: $(SRC)/server.c $(SRC)/ipc_utils.c $(SRC)/ipc_utils.h
	$(CC) $(CFLAGS) $(SRC)/server.c $(SRC)/ipc_utils.c -o $(BIN)/server $(LDFLAGS)

client: $(SRC)/client.c $(SRC)/ipc_utils.c $(SRC)/ipc_utils.h
	$(CC) $(CFLAGS) $(SRC)/client.c $(SRC)/ipc_utils.c -o $(BIN)/client $(LDFLAGS)

test: tests/test_ipc.c $(SRC)/ipc_utils.c $(SRC)/ipc_utils.h
	$(CC) $(CFLAGS) tests/test_ipc.c $(SRC)/ipc_utils.c -o $(BIN)/test_ipc $(LDFLAGS)

clean:
	rm -f $(BIN)/server $(BIN)/client $(BIN)/test_ipc chat_buffer.dat chat_history.txt
