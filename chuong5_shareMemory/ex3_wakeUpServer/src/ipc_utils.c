#define _GNU_SOURCE
#include "ipc_utils.h"
#include <sys/mman.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>

int shm_create(void) {
    shm_unlink(SHM_NAME);
    int fd = shm_open(SHM_NAME, O_CREAT | O_RDWR, 0666);
    if (fd == -1) { perror("shm_open create"); return -1; }
    if (ftruncate(fd, SHM_SIZE) == -1) { perror("ftruncate"); close(fd); return -1; }
    return fd;
}

int shm_open_existing(void) {
    int fd = shm_open(SHM_NAME, O_RDWR, 0666);
    if (fd == -1) { perror("shm_open existing"); return -1; }
    return fd;
}

void shm_close(int fd) { if (fd != -1) close(fd); }
void shm_unlink_resource(void) { shm_unlink(SHM_NAME); }

struct shared_block* shm_map(int fd) {
    void *ptr = mmap(NULL, SHM_SIZE, PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);
    if (ptr == MAP_FAILED) { perror("mmap"); return NULL; }
    return (struct shared_block*)ptr;
}

void shm_unmap(struct shared_block* ptr) {
    if (ptr != NULL && ptr != MAP_FAILED) munmap(ptr, SHM_SIZE);
}
