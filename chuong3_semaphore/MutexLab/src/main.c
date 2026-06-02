#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

#include "../include/file_writer.h"

#define LOOP_COUNT 10
#define OUTPUT_FILE "shared_output.txt"

void *thread_function(void *arg)
{
    int thread_id = *((int *)arg);

    char buffer[128];

    for (int i = 0; i < LOOP_COUNT; i++)
    {
        snprintf(
            buffer,
            sizeof(buffer),
            "Thread %d ghi dong thu %d\n",
            thread_id,
            i + 1
        );

        safe_write_to_file(OUTPUT_FILE, buffer);

        usleep(100000);
    }

    pthread_exit(NULL);
}

int main()
{
    pthread_t thread1, thread2;

    int id1 = 1;
    int id2 = 2;

    if (pthread_mutex_init(&file_mutex, NULL) != 0)
    {
        fprintf(stderr, "Mutex init failed\n");
        return 1;
    }

    if (pthread_create(&thread1, NULL, thread_function, &id1) != 0)
    {
        fprintf(stderr, "Failed to create thread1\n");

        pthread_mutex_destroy(&file_mutex);

        return 1;
    }

    if (pthread_create(&thread2, NULL, thread_function, &id2) != 0)
    {
        fprintf(stderr, "Failed to create thread2\n");

        pthread_mutex_destroy(&file_mutex);

        return 1;
    }

    pthread_join(thread1, NULL);
    pthread_join(thread2, NULL);

    pthread_mutex_destroy(&file_mutex);

    printf("Hoan thanh ghi file.\n");

    return 0;
}