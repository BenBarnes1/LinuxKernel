#define _GNU_SOURCE
#include "ipc_utils.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <signal.h>
#include <unistd.h>

static int shm_fd = -1;
static struct shared_block *shared_mem = NULL;

/* Biến cờ an toàn khi dùng với signal (Async-Signal-Safe) */
static volatile sig_atomic_t running = 1;
static volatile sig_atomic_t awake = 0;

void sigusr1_handler(int sig) {
    (void)sig;
    awake = 1; /* Chỉ set cờ, tuyệt đối KHÔNG dùng printf hay fopen ở đây */
}

void sigint_handler(int sig) {
    (void)sig;
    running = 0;
    awake = 1; /* Kích dậy để thoát vòng lặp */
}

void cleanup(void) {
    printf("\n[Server] Cleaning up...\n");
    if (shared_mem != NULL) shm_unmap(shared_mem);
    if (shm_fd != -1) shm_close(shm_fd);
    shm_unlink_resource();
}

int main(void) {
    struct sigaction sa_usr, sa_int;
    
    memset(&sa_usr, 0, sizeof(sa_usr));
    sa_usr.sa_handler = sigusr1_handler;
    sigaction(SIGUSR1, &sa_usr, NULL);

    memset(&sa_int, 0, sizeof(sa_int));
    sa_int.sa_handler = sigint_handler;
    sigaction(SIGINT, &sa_int, NULL);

    shm_fd = shm_create();
    if (shm_fd == -1) exit(EXIT_FAILURE);

    shared_mem = shm_map(shm_fd);
    if (shared_mem == NULL) { cleanup(); exit(EXIT_FAILURE); }

    memset(shared_mem, 0, SHM_SIZE);
    shared_mem->server_pid = getpid();
    shared_mem->is_new_data = 0;

    printf("[Server] Khởi động thành công! PID = %d\n", shared_mem->server_pid);
    printf("[Server] Đang ngủ đông (pause)... Chờ Client đánh thức.\n");

    while (running) {
        if (!awake) {
            pause(); /* Ngủ đông, CPU = 0% */
        }
        
        if (!running) break;

        /* Xử lý an toàn ngoài hàm ngắt */
        if (awake && shared_mem->is_new_data == 1) {
            printf("[Server] Vừa tỉnh dậy! Nhận thông tin: Tên: %s | Tuổi: %d\n", 
                   shared_mem->payload.name, shared_mem->payload.tuoi);
            
            /* Ghi file log */
            FILE *f = fopen("server_log.txt", "a");
            if (f) {
                fprintf(f, "Name: %s, Age: %d\n", shared_mem->payload.name, shared_mem->payload.tuoi);
                fclose(f);
                printf("[Server] Đã lưu vào server_log.txt\n");
            } else {
                perror("[Server] Lỗi mở file log");
            }
            
            shared_mem->is_new_data = 0; /* Reset cờ */
            awake = 0; /* Đi ngủ tiếp */
            printf("\n[Server] Đi ngủ tiếp đây...\n");
        }
    }

    cleanup();
    return EXIT_SUCCESS;
}
