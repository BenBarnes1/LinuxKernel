#include "sync_utils.h"
#include <string.h>
#include <errno.h>

/* Khởi tạo dữ liệu chung */
shared_data_t* init_shared_data(const char *file1_path, const char *file2_path)
{
    shared_data_t *data = (shared_data_t *)malloc(sizeof(shared_data_t));
    if (data == NULL) {
        perror("malloc");
        return NULL;
    }

    data->counter = 0;

    /* Mở các file ở chế độ append */
    data->file1 = fopen(file1_path, "a");
    if (data->file1 == NULL) {
        perror("fopen file1");
        free(data);
        return NULL;
    }

    data->file2 = fopen(file2_path, "a");
    if (data->file2 == NULL) {
        perror("fopen file2");
        fclose(data->file1);
        free(data);
        return NULL;
    }

    /* Khởi tạo Semaphore mutex (giá trị ban đầu = 1) */
    data->sem_mutex = (sem_t *)malloc(sizeof(sem_t));
    if (data->sem_mutex == NULL) {
        perror("malloc sem_mutex");
        fclose(data->file1);
        fclose(data->file2);
        free(data);
        return NULL;
    }

    if (sem_init(data->sem_mutex, 0, 1) == -1) {
        perror("sem_init mutex");
        free(data->sem_mutex);
        fclose(data->file1);
        fclose(data->file2);
        free(data);
        return NULL;
    }

    /* Khởi tạo mảng 3 semaphore để điều phối thứ tự (turn-taking) */
    data->sem_thread_order = (sem_t *)malloc(3 * sizeof(sem_t));
    if (data->sem_thread_order == NULL) {
        perror("malloc sem_thread_order");
        sem_destroy(data->sem_mutex);
        free(data->sem_mutex);
        fclose(data->file1);
        fclose(data->file2);
        free(data);
        return NULL;
    }

    /* Thread 0 bắt đầu, thread 1 và 2 chờ */
    if (sem_init(&data->sem_thread_order[0], 0, 1) == -1 ||
        sem_init(&data->sem_thread_order[1], 0, 0) == -1 ||
        sem_init(&data->sem_thread_order[2], 0, 0) == -1) {
        perror("sem_init thread_order");
        sem_destroy(data->sem_mutex);
        free(data->sem_mutex);
        free(data->sem_thread_order);
        fclose(data->file1);
        fclose(data->file2);
        free(data);
        return NULL;
    }

    return data;
}

/* Dọn dẹp tài nguyên */
void cleanup_shared_data(shared_data_t *data)
{
    if (data == NULL) {
        return;
    }

    if (data->sem_mutex != NULL) {
        sem_destroy(data->sem_mutex);
        free(data->sem_mutex);
    }

    if (data->sem_thread_order != NULL) {
        for (int i = 0; i < 3; i++) {
            sem_destroy(&data->sem_thread_order[i]);
        }
        free(data->sem_thread_order);
    }

    if (data->file1 != NULL) {
        fclose(data->file1);
    }

    if (data->file2 != NULL) {
        fclose(data->file2);
    }

    free(data);
}

/* Tăng biến chung và ghi vào file (Critical Section) */
void increment_and_write(shared_data_t *data, int thread_id)
{
    if (data == NULL) {
        return;
    }

    int next_thread_id;

    /* Chờ đến lượt của thread này */
    if (sem_wait(&data->sem_thread_order[thread_id]) == -1) {
        perror("sem_wait");
        return;
    }

    /* Vào critical section: mutex lock */
    if (sem_wait(data->sem_mutex) == -1) {
        perror("sem_wait mutex");
        return;
    }

    /* Tăng biến chung */
    data->counter++;
    int current_value = data->counter;

    /* Ghi vào file dựa trên giá trị: số chẵn -> file1, số lẻ -> file2 */
    FILE *target_file = (current_value % 2 == 0) ? data->file1 : data->file2;
    if (fprintf(target_file, "Thread %d: counter = %d\n", thread_id, current_value) < 0) {
        perror("fprintf");
    }
    fflush(target_file); /* Đảm bảo ghi ngay vào đĩa */

    /* Ra khỏi critical section: mutex unlock */
    if (sem_post(data->sem_mutex) == -1) {
        perror("sem_post mutex");
        return;
    }

    /* Tín hiệu cho thread tiếp theo */
    next_thread_id = (thread_id + 1) % 3;
    if (sem_post(&data->sem_thread_order[next_thread_id]) == -1) {
        perror("sem_post");
        return;
    }
}
