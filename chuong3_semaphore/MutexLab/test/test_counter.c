#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define LOOP_COUNT 100000

int counter = 0;

pthread_mutex_t counter_mutex;

void *increase_counter(void *arg)
{
    for (int i = 0; i < LOOP_COUNT; i++)
    {
        pthread_mutex_lock(&counter_mutex);

        counter++;

        pthread_mutex_unlock(&counter_mutex);
    }

    pthread_exit(NULL);
}

int main()
{
    pthread_t t1, t2;

    if (pthread_mutex_init(&counter_mutex, NULL) != 0)
    {
        fprintf(stderr, "Mutex init failed\n");
        return 1;
    }

    if (pthread_create(&t1, NULL, increase_counter, NULL) != 0)
    {
        fprintf(stderr, "Create thread t1 failed\n");
        return 1;
    }

    if (pthread_create(&t2, NULL, increase_counter, NULL) != 0)
    {
        fprintf(stderr, "Create thread t2 failed\n");
        return 1;
    }

    pthread_join(t1, NULL);
    pthread_join(t2, NULL);

    pthread_mutex_destroy(&counter_mutex);

    int expected = LOOP_COUNT * 2;

    printf("Counter = %d\n", counter);
    printf("Expected = %d\n", expected);

    if (counter == expected)
    {
        printf("UNIT TEST PASSED\n");
    }
    else
    {
        printf("UNIT TEST FAILED\n");
    }

    return 0;
}