#define _POSIX_C_SOURCE 200809L

#include "ipc_utils.h"
#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <unistd.h>

int init_shared_memory(const char *path, int create, int *out_fd, ChatBuffer **out_buf) {
    if (path == NULL || out_fd == NULL || out_buf == NULL) {
        errno = EINVAL;
        return -1;
    }

    int fd = open(path, O_RDWR | O_CREAT, 0600);
    if (fd < 0) {
        return -1;
    }

    size_t map_size = sizeof(ChatBuffer);
    if (create) {
        if (ftruncate(fd, (off_t)map_size) < 0) {
            close(fd);
            return -1;
        }
    } else {
        struct stat st;
        if (fstat(fd, &st) < 0) {
            close(fd);
            return -1;
        }
        if ((size_t)st.st_size < map_size) {
            if (ftruncate(fd, (off_t)map_size) < 0) {
                close(fd);
                return -1;
            }
        }
    }

    void *address = mmap(NULL, map_size, PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);
    if (address == MAP_FAILED) {
        close(fd);
        return -1;
    }

    if (create) {
        memset(address, 0, map_size);
    }

    *out_fd = fd;
    *out_buf = (ChatBuffer *)address;
    return 0;
}

int cleanup_shared_memory(int fd, ChatBuffer *buf, size_t size) {
    int result = 0;
    if (buf != NULL) {
        if (munmap((void *)buf, size) < 0) {
            result = -1;
        }
    }
    if (fd >= 0) {
        if (close(fd) < 0) {
            result = -1;
        }
    }
    return result;
}

sem_t *open_ipc_semaphore(int create) {
    sem_t *sem = sem_open(IPC_SEM_NAME, create ? O_CREAT : 0, 0600, 1);
    return sem;
}

int close_ipc_semaphore(sem_t *sem, int unlink_flag) {
    int result = 0;
    if (sem != NULL && sem != SEM_FAILED) {
        if (sem_close(sem) < 0) {
            result = -1;
        }
    }
    if (unlink_flag) {
        if (sem_unlink(IPC_SEM_NAME) < 0) {
            result = -1;
        }
    }
    return result;
}

void pack_message(const char *sender, const char *text, ChatMessage *out_msg) {
    if (out_msg == NULL) {
        return;
    }

    memset(out_msg, 0, sizeof(ChatMessage));
    if (sender != NULL) {
        strncpy(out_msg->sender, sender, CHAT_SENDER_LEN - 1);
    }
    if (text != NULL) {
        strncpy(out_msg->message, text, CHAT_MESSAGE_LEN - 1);
    }
    out_msg->message[CHAT_MESSAGE_LEN - 1] = '\0';
    out_msg->sender[CHAT_SENDER_LEN - 1] = '\0';
    out_msg->is_new = 1;
}

int format_history_entry(const ChatMessage *msg, char *dest, size_t dest_size) {
    if (msg == NULL || dest == NULL || dest_size == 0) {
        return -1;
    }

    int written = snprintf(dest, dest_size, "[%s] %s\n", msg->sender, msg->message);
    if (written < 0 || (size_t)written >= dest_size) {
        return -1;
    }
    return 0;
}

void dump_chat_history(const ChatBuffer *buf, const char *filename) {
    if (buf == NULL || filename == NULL) {
        return;
    }

    FILE *file = fopen(filename, "w");
    if (file == NULL) {
        return;
    }

    size_t index = buf->read_index;
    size_t count = 0;
    while (count < CHAT_BUFFER_SIZE) {
        const ChatMessage *msg = &buf->messages[index];
        if (msg->sender[0] != '\0' || msg->message[0] != '\0') {
            fprintf(file, "[%s] %s\n", msg->sender, msg->message);
        }
        index = (index + 1) % CHAT_BUFFER_SIZE;
        count++;
    }

    fclose(file);
}
