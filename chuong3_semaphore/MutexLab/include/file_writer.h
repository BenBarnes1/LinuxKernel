#ifndef FILE_WRITER_H
#define FILE_WRITER_H

#include <pthread.h>

extern pthread_mutex_t file_mutex;

void safe_write_to_file(const char *filename, const char *message);

#endif