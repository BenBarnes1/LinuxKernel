CC = gcc
CFLAGS = -Wall -Wextra -std=gnu99 -g

all: bin/ex1_file_seek bin/ex2_dir_list bin/ex3_driver_test

bin/ex1_file_seek: src/ex1_file_seek.c
	$(CC) $(CFLAGS) -o $@ $^

bin/ex2_dir_list: src/ex2_dir_list.c
	$(CC) $(CFLAGS) -o $@ $^

bin/ex3_driver_test: src/ex3_driver_test.c
	$(CC) $(CFLAGS) -o $@ $^

test: tests/test_fs.c
	$(CC) $(CFLAGS) -o bin/test_fs $^
	./bin/test_fs

clean:
	rm -f bin/* /tmp/test_ai_file.txt /tmp/ex1_test_file.txt
