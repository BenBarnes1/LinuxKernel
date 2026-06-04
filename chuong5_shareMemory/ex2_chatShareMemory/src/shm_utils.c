#define _POSIX_C_SOURCE 200809L
#include "shm_utils.h"
#include <sys/mman.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <sys/types.h>

/* Global pointers to semaphores */
static sem_t *sem_mutex = NULL;
static sem_t *sem_full = NULL;
static sem_t *sem_empty = NULL;

/* Create shared memory (called by server) */
int shm_create(void) {
    int shm_fd;
    
    /* Remove old shared memory if exists */
    shm_unlink(SHM_NAME);
    
    /* Create new shared memory object */
    shm_fd = shm_open(SHM_NAME, O_CREAT | O_RDWR, S_IRUSR | S_IWUSR);
    if (shm_fd == -1) {
        perror("shm_open (create)");
        return -1;
    }
    
    /* Set size */
    if (ftruncate(shm_fd, SHM_SIZE) == -1) {
        perror("ftruncate");
        close(shm_fd);
        return -1;
    }
    
    return shm_fd;
}

/* Open existing shared memory (called by client) */
int shm_open_existing(void) {
    int shm_fd;
    
    shm_fd = shm_open(SHM_NAME, O_RDWR, S_IRUSR | S_IWUSR);
    if (shm_fd == -1) {
        perror("shm_open (existing)");
        return -1;
    }
    
    return shm_fd;
}

/* Close shared memory file descriptor */
void shm_close(int shm_fd) {
    if (shm_fd != -1) {
        close(shm_fd);
    }
}

/* Unlink shared memory resource */
void shm_unlink_resource(void) {
    shm_unlink(SHM_NAME);
}

/* Map shared memory to address space */
Message* shm_map(int shm_fd) {
    Message *ptr;
    
    ptr = (Message *)mmap(NULL, SHM_SIZE, PROT_READ | PROT_WRITE, 
                          MAP_SHARED, shm_fd, 0);
    if (ptr == MAP_FAILED) {
        perror("mmap");
        return NULL;
    }
    
    return ptr;
}

/* Unmap shared memory */
void shm_unmap(Message *ptr) {
    if (ptr != NULL && ptr != MAP_FAILED) {
        munmap(ptr, SHM_SIZE);
    }
}

/* Create mutex semaphore (for server) */
sem_t* sem_create_mutex(void) {
    sem_t *sem;
    
    sem_unlink(SEM_MUTEX);
    sem = sem_open(SEM_MUTEX, O_CREAT, S_IRUSR | S_IWUSR, 1);
    if (sem == SEM_FAILED) {
        perror("sem_open (mutex create)");
        return NULL;
    }
    
    sem_mutex = sem;
    return sem;
}

/* Create full semaphore (for server) */
sem_t* sem_create_full(void) {
    sem_t *sem;
    
    sem_unlink(SEM_FULL);
    sem = sem_open(SEM_FULL, O_CREAT, S_IRUSR | S_IWUSR, 0);
    if (sem == SEM_FAILED) {
        perror("sem_open (full create)");
        return NULL;
    }
    
    sem_full = sem;
    return sem;
}

/* Create empty semaphore (for server) */
sem_t* sem_create_empty(void) {
    sem_t *sem;
    
    sem_unlink(SEM_EMPTY);
    sem = sem_open(SEM_EMPTY, O_CREAT, S_IRUSR | S_IWUSR, 10);
    if (sem == SEM_FAILED) {
        perror("sem_open (empty create)");
        return NULL;
    }
    
    sem_empty = sem;
    return sem;
}

/* Open existing mutex semaphore (for client) */
sem_t* sem_open_mutex(void) {
    sem_t *sem;
    
    sem = sem_open(SEM_MUTEX, 0);
    if (sem == SEM_FAILED) {
        perror("sem_open (mutex existing)");
        return NULL;
    }
    
    sem_mutex = sem;
    return sem;
}

/* Open existing full semaphore (for client) */
sem_t* sem_open_full(void) {
    sem_t *sem;
    
    sem = sem_open(SEM_FULL, 0);
    if (sem == SEM_FAILED) {
        perror("sem_open (full existing)");
        return NULL;
    }
    
    sem_full = sem;
    return sem;
}

/* Open existing empty semaphore (for client) */
sem_t* sem_open_empty(void) {
    sem_t *sem;
    
    sem = sem_open(SEM_EMPTY, 0);
    if (sem == SEM_FAILED) {
        perror("sem_open (empty existing)");
        return NULL;
    }
    
    sem_empty = sem;
    return sem;
}

/* Clean up semaphores */
void sem_cleanup(void) {
    if (sem_mutex != NULL && sem_mutex != SEM_FAILED) {
        sem_close(sem_mutex);
        sem_unlink(SEM_MUTEX);
    }
    if (sem_full != NULL && sem_full != SEM_FAILED) {
        sem_close(sem_full);
        sem_unlink(SEM_FULL);
    }
    if (sem_empty != NULL && sem_empty != SEM_FAILED) {
        sem_close(sem_empty);
        sem_unlink(SEM_EMPTY);
    }
}

/* Initialize message structure */
void message_init(Message *msg, const char *sender, const char *text) {
    if (msg == NULL || sender == NULL || text == NULL) {
        return;
    }
    
    strncpy(msg->sender, sender, MAX_SENDER_LEN - 1);
    msg->sender[MAX_SENDER_LEN - 1] = '\0';
    
    strncpy(msg->message, text, MAX_MESSAGE_LEN - 1);
    msg->message[MAX_MESSAGE_LEN - 1] = '\0';
    
    msg->status = 1;
}

/* Print message */
void message_print(const Message *msg) {
    if (msg == NULL) {
        return;
    }
    
    printf("[%s]: %s\n", msg->sender, msg->message);
}
