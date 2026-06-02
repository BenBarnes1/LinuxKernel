#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#include "../include/file_writer.h"

pthread_mutex_t file_mutex;

void safe_write_to_file(const char *filename, const char *message)
{
    pthread_mutex_lock(&file_mutex);

    FILE *fp = fopen(filename, "a");

    if (fp == NULL)
    {
        perror("Error opening file");

        pthread_mutex_unlock(&file_mutex);
        return;
    }

    fprintf(fp, "%s", message);

    fclose(fp);

    pthread_mutex_unlock(&file_mutex);
}