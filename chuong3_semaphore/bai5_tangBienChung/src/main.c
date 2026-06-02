#include "sync_utils.h"
#include <unistd.h>

#define NUM_THREADS 3
#define NUM_ITERATIONS 10

shared_data_t *global_data = NULL;

/* Hàm thực thi của thread */
void* thread_function(void *arg)
{
    int thread_id = *(int *)arg;
    free(arg); /* Giải phóng bộ nhớ của thread_id */

    for (int i = 0; i < NUM_ITERATIONS; i++) {
        increment_and_write(global_data, thread_id);
    }

    return NULL;
}

int main(void)
{
    pthread_t threads[NUM_THREADS];
    int i;
    int *thread_ids[NUM_THREADS];

    printf("=== Chương trình Multithreading với Semaphore ===\n");
    printf("Tạo %d luồng, mỗi luồng tăng biến chung %d lần\n", NUM_THREADS, NUM_ITERATIONS);
    printf("Giá trị lẻ ghi vào output1.txt, giá trị chẵn ghi vào output2.txt\n\n");

    /* Khởi tạo dữ liệu chung */
    global_data = init_shared_data("bin/output1.txt", "bin/output2.txt");
    if (global_data == NULL) {
        fprintf(stderr, "Lỗi: Không thể khởi tạo dữ liệu chung\n");
        return EXIT_FAILURE;
    }

    /* Tạo 3 luồng */
    for (i = 0; i < NUM_THREADS; i++) {
        thread_ids[i] = (int *)malloc(sizeof(int));
        if (thread_ids[i] == NULL) {
            perror("malloc thread_id");
            cleanup_shared_data(global_data);
            return EXIT_FAILURE;
        }

        *thread_ids[i] = i;

        if (pthread_create(&threads[i], NULL, thread_function, (void *)thread_ids[i]) != 0) {
            perror("pthread_create");
            free(thread_ids[i]);
            cleanup_shared_data(global_data);
            return EXIT_FAILURE;
        }

        printf("Tạo thread %d\n", i);
    }

    /* Chờ tất cả luồng hoàn tất */
    printf("\nChờ các luồng hoàn tất...\n");
    for (i = 0; i < NUM_THREADS; i++) {
        if (pthread_join(threads[i], NULL) != 0) {
            perror("pthread_join");
            cleanup_shared_data(global_data);
            return EXIT_FAILURE;
        }

        printf("Luồng %d hoàn tất\n", i);
    }

    printf("\n=== Chương trình kết thúc ===\n");
    printf("Giá trị cuối cùng của counter: %d\n", global_data->counter);
    printf("Dữ liệu đã được ghi vào bin/output1.txt và bin/output2.txt\n");

    /* Dọn dẹp tài nguyên */
    cleanup_shared_data(global_data);

    return EXIT_SUCCESS;
}
