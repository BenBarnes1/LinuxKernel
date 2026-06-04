#define _GNU_SOURCE
#include "shm_utils.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <signal.h>
#include <unistd.h>
#include <pthread.h>

static int shm_fd = -1;
static Message *shared_mem = NULL;
static sem_t *sem_mutex = NULL;
static sem_t *sem_full = NULL;
static sem_t *sem_empty = NULL;
static volatile int running = 1;
static char my_name[MAX_SENDER_LEN];

void signal_handler(int sig) {
    if (sig == SIGINT) {
        printf("\n[Client] Disconnecting...\n");
        running = 0;
    }
}

void setup_signal_handler(void) {
    struct sigaction sa;
    memset(&sa, 0, sizeof(sa));
    sa.sa_handler = signal_handler;
    sigaction(SIGINT, &sa, NULL);
}

void cleanup(void) {
    printf("[Client] Cleaning up...\n");
    if (shared_mem != NULL) shm_unmap(shared_mem);
    if (shm_fd != -1) shm_close(shm_fd);
    if (sem_mutex != NULL && sem_mutex != SEM_FAILED) sem_close(sem_mutex);
    if (sem_full != NULL && sem_full != SEM_FAILED) sem_close(sem_full);
    if (sem_empty != NULL && sem_empty != SEM_FAILED) sem_close(sem_empty);
}

/* Luồng chuyên nhận tin nhắn từ Server */
void* receive_thread_func(void* arg) {
    (void)arg;
    while (running) {
        if (sem_wait(sem_full) == -1) break;
        if (!running) break;

        sem_wait(sem_mutex);
        int is_my_own_message = 1;

        for (int i = 0; i < 10; i++) {
            if (shared_mem[i].status == 1 && strcmp(shared_mem[i].sender, my_name) != 0) {
                printf("\r[%s]: %s\n", shared_mem[i].sender, shared_mem[i].message);
                printf("[%s] > ", my_name);
                fflush(stdout);
                
                shared_mem[i].status = 0;
                is_my_own_message = 0;
                break;
            }
        }
        sem_post(sem_mutex);

        if (is_my_own_message) {
            sem_post(sem_full);
            usleep(10000);
        } else {
            sem_post(sem_empty);
        }
    }
    return NULL;
}

int main(void) {
    setup_signal_handler();

    // Khởi tạo tên Client dựa vào PID để không trùng nhau
    snprintf(my_name, sizeof(my_name), "Client_%d", getpid());

    shm_fd = shm_open_existing();
    if (shm_fd == -1) { 
        fprintf(stderr, "Server chưa chạy! Hãy bật Server trước.\n");
        exit(EXIT_FAILURE); 
    }

    shared_mem = shm_map(shm_fd);
    if (shared_mem == NULL) { cleanup(); exit(EXIT_FAILURE); }

    sem_mutex = sem_open_mutex();
    sem_full = sem_open_full();
    sem_empty = sem_open_empty();

    if (!sem_mutex || !sem_full || !sem_empty) { cleanup(); exit(EXIT_FAILURE); }

    printf("[Client] Connected to server as %s\n", my_name);

    pthread_t recv_tid;
    if (pthread_create(&recv_tid, NULL, receive_thread_func, NULL) != 0) {
        perror("pthread_create");
        cleanup();
        exit(EXIT_FAILURE);
    }

    char input_buffer[MAX_MESSAGE_LEN];
    while (running) {
        printf("[%s] > ", my_name);
        if (fgets(input_buffer, sizeof(input_buffer), stdin) == NULL) break;

        input_buffer[strcspn(input_buffer, "\n")] = 0;
        if (strlen(input_buffer) == 0) continue;

        sem_wait(sem_empty);
        sem_wait(sem_mutex);

        for (int i = 0; i < 10; i++) {
            if (shared_mem[i].status == 0) {
                message_init(&shared_mem[i], my_name, input_buffer);
                break;
            }
        }

        sem_post(sem_mutex);
        sem_post(sem_full);
    }

    pthread_cancel(recv_tid);
    pthread_join(recv_tid, NULL);
    cleanup();
    return EXIT_SUCCESS;
}