#ifndef IPC_UTILS_H
#define IPC_UTILS_H

#include <stddef.h>
#include <semaphore.h>

#define CHAT_SENDER_LEN 32
#define CHAT_MESSAGE_LEN 256
#define CHAT_BUFFER_SIZE 128
#define IPC_FILE_PATH "chat_buffer.dat"
#define IPC_SEM_NAME "/chat_ipc_sem"
#define CHAT_HISTORY_FILE "chat_history.txt"

typedef struct {
    char sender[CHAT_SENDER_LEN];
    char message[CHAT_MESSAGE_LEN];
    int is_new;
} ChatMessage;

typedef struct {
    size_t write_index;
    size_t read_index;
    ChatMessage messages[CHAT_BUFFER_SIZE];
} ChatBuffer;

int init_shared_memory(const char *path, int create, int *out_fd, ChatBuffer **out_buf);
int cleanup_shared_memory(int fd, ChatBuffer *buf, size_t size);
sem_t *open_ipc_semaphore(int create);
int close_ipc_semaphore(sem_t *sem, int unlink_flag);
void pack_message(const char *sender, const char *text, ChatMessage *out_msg);
int format_history_entry(const ChatMessage *msg, char *dest, size_t dest_size);
void dump_chat_history(const ChatBuffer *buf, const char *filename);

#endif // IPC_UTILS_H
