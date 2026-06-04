#ifndef IPC_UTILS_H
#define IPC_UTILS_H

#include <sys/types.h>

#define SHM_NAME "/signal_shm_data"

/* Cấu trúc dữ liệu theo đúng yêu cầu đề bài */
struct data {
    char name[25];
    int tuoi;
};

/* Bọc thêm PID của server và cờ trạng thái để client dễ dàng tìm thấy */
struct shared_block {
    pid_t server_pid;
    int is_new_data;
    struct data payload;
};

#define SHM_SIZE sizeof(struct shared_block)

int shm_create(void);
int shm_open_existing(void);
void shm_close(int shm_fd);
void shm_unlink_resource(void);
struct shared_block* shm_map(int shm_fd);
void shm_unmap(struct shared_block* ptr);

#endif
