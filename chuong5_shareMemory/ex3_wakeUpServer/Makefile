CC = gcc
CFLAGS = -Wall -Wextra -std=gnu99 -g
LDFLAGS = -lrt

all: bin/server bin/client

bin/server: src/server.c src/ipc_utils.c
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)

bin/client: src/client.c src/ipc_utils.c
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)

clean:
	rm -f bin/server bin/client server_log.txt
	rm -f /dev/shm/signal_shm_data
