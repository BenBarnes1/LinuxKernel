#define _GNU_SOURCE
#include "ipc_utils.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <signal.h>

int main(void) {
    int shm_fd = shm_open_existing();
    if (shm_fd == -1) {
        fprintf(stderr, "Server chưa chạy! Mày phải chạy Server trước.\n");
        exit(EXIT_FAILURE);
    }

    struct shared_block *shared_mem = shm_map(shm_fd);
    if (shared_mem == NULL) { shm_close(shm_fd); exit(EXIT_FAILURE); }

    pid_t target_pid = shared_mem->server_pid;
    printf("[Client] Kết nối thành công! Đã tìm thấy Server PID: %d\n\n", target_pid);

    char input_buffer[100];
    
    while (1) {
        printf("--- Nhập thông tin (Gõ 'exit' ở phần Tên để thoát) ---\n");
        printf("Tên (tối đa 24 ký tự): ");
        if (fgets(input_buffer, sizeof(input_buffer), stdin) == NULL) break;
        input_buffer[strcspn(input_buffer, "\n")] = 0;

        if (strcmp(input_buffer, "exit") == 0) break;

        /* Ghi vào shared memory (Truncate tên nếu dài quá) */
        strncpy(shared_mem->payload.name, input_buffer, sizeof(shared_mem->payload.name) - 1);
        shared_mem->payload.name[sizeof(shared_mem->payload.name) - 1] = '\0';

        printf("Tuổi: ");
        if (fgets(input_buffer, sizeof(input_buffer), stdin) == NULL) break;
        shared_mem->payload.tuoi = atoi(input_buffer);

        /* Gắn cờ và báo thức Server */
        shared_mem->is_new_data = 1;
        printf("[Client] Đã gửi data. Đang chích điện (SIGUSR1) gọi Server dậy...\n\n");
        kill(target_pid, SIGUSR1);
        
        /* Nghỉ một chút để tránh dội lệnh */
        usleep(50000); 
    }

    shm_unmap(shared_mem);
    shm_close(shm_fd);
    return EXIT_SUCCESS;
}
