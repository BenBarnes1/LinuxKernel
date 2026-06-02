#ifndef SYNC_UTILS_H
#define SYNC_UTILS_H

#include <stdio.h>
#include <stdlib.h>
#include <semaphore.h>
#include <pthread.h>

/* Shared data structure */
typedef struct {
    int counter;                /* Biến đếm chung */
    FILE *file1;               /* File output1.txt */
    FILE *file2;               /* File output2.txt */
    sem_t *sem_mutex;          /* Semaphore để bảo vệ critical section */
    sem_t *sem_thread_order;   /* Mảng semaphore để điều phối thứ tự luồng */
} shared_data_t;

/* Hàm khởi tạo */
shared_data_t* init_shared_data(const char *file1_path, const char *file2_path);

/* Hàm hủy */
void cleanup_shared_data(shared_data_t *data);

/* Hàm tăng biến chung và ghi file */
void increment_and_write(shared_data_t *data, int thread_id);

#endif
