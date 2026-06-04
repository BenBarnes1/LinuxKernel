#define _GNU_SOURCE // Fix lỗi compiler warnings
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
static const char *MY_NAME = "Server";

/* Signal handler */
void signal_handler(int sig) {
    if (sig == SIGINT) {
        printf("\n[Server] Shutting down...\n");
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
    printf("[Server] Cleaning up resources...\n");
    if (shared_mem != NULL) shm_unmap(shared_mem);
    if (shm_fd != -1) shm_close(shm_fd);
    shm_unlink_resource();
    if (sem_mutex != NULL && sem_mutex != SEM_FAILED) { sem_close(sem_mutex); sem_unlink(SEM_MUTEX); }
    if (sem_full != NULL && sem_full != SEM_FAILED) { sem_close(sem_full); sem_unlink(SEM_FULL); }
    if (sem_empty != NULL && sem_empty != SEM_FAILED) { sem_close(sem_empty); sem_unlink(SEM_EMPTY); }
}

/* Luồng chuyên nhận tin nhắn */
void* receive_thread_func(void* arg) {
    (void)arg;
    while (running) {
        if (sem_wait(sem_full) == -1) break;
        if (!running) break;

        sem_wait(sem_mutex);
        int is_my_own_message = 1;

        for (int i = 0; i < 10; i++) {
            // Nếu có tin nhắn mới VÀ người gửi không phải là mình
            if (shared_mem[i].status == 1 && strcmp(shared_mem[i].sender, MY_NAME) != 0) {
                printf("\r[%s]: %s\n", shared_mem[i].sender, shared_mem[i].message);
                printf("[%s] > ", MY_NAME); // In lại dấu nhắc mờ
                fflush(stdout);
                
                shared_mem[i].status = 0; // Đánh dấu đã đọc
                is_my_own_message = 0;
                break;
            }
        }
        sem_post(sem_mutex);

        if (is_my_own_message) {
            // Đánh thức nhầm (tin nhắn do chính mình gửi), trả lại token cho đối phương
            sem_post(sem_full);
            usleep(10000); // Ngủ 10ms để tránh vòng lặp bận (busy waiting)
        } else {
            // Đã đọc thành công, báo hiệu có thêm 1 ô trống
            sem_post(sem_empty);
        }
    }
    return NULL;
}

int main(void) {
    setup_signal_handler();

    shm_fd = shm_create();
    if (shm_fd == -1) { cleanup(); exit(EXIT_FAILURE); }

    shared_mem = shm_map(shm_fd);
    if (shared_mem == NULL) { cleanup(); exit(EXIT_FAILURE); }
    memset(shared_mem, 0, SHM_SIZE);

    sem_mutex = sem_create_mutex();
    sem_full = sem_create_full();
    sem_empty = sem_create_empty();

    if (!sem_mutex || !sem_full || !sem_empty) { cleanup(); exit(EXIT_FAILURE); }

    printf("[Server] Shared memory created. Waiting for client...\n");

    // Tạo luồng lắng nghe tin nhắn
    pthread_t recv_tid;
    if (pthread_create(&recv_tid, NULL, receive_thread_func, NULL) != 0) {
        perror("pthread_create");
        cleanup();
        exit(EXIT_FAILURE);
    }

    // Luồng chính: Xử lý gửi tin nhắn từ bàn phím
    char input_buffer[MAX_MESSAGE_LEN];
    while (running) {
        printf("[%s] > ", MY_NAME);
        if (fgets(input_buffer, sizeof(input_buffer), stdin) == NULL) break;

        // Xóa ký tự xuống dòng
        input_buffer[strcspn(input_buffer, "\n")] = 0;
        
        if (strlen(input_buffer) == 0) continue; // Bỏ qua nếu nhấn Enter không

        // Chờ có ô trống để ghi
        sem_wait(sem_empty);
        sem_wait(sem_mutex);

        for (int i = 0; i < 10; i++) {
            if (shared_mem[i].status == 0) {
                message_init(&shared_mem[i], MY_NAME, input_buffer);
                break;
            }
        }

        sem_post(sem_mutex);
        sem_post(sem_full); // Báo có tin nhắn mới
    }

    // Đợi luồng kết thúc và dọn dẹp
    pthread_cancel(recv_tid);
    pthread_join(recv_tid, NULL);
    cleanup();
    return EXIT_SUCCESS;
}