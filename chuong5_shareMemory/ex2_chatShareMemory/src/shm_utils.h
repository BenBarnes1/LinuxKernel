#ifndef SHM_UTILS_H
#define SHM_UTILS_H

#include <stdint.h>
#include <semaphore.h>

/* Fixed-size message structure */
#define MAX_SENDER_LEN   32
#define MAX_MESSAGE_LEN  256

typedef struct {
    char sender[MAX_SENDER_LEN];
    char message[MAX_MESSAGE_LEN];
    int status;                    /* 0: empty, 1: filled, 2: read */
    int msg_id;                    /* Message ID */
} Message;

/* Shared Memory configuration */
#define SHM_NAME "/chat_shm"
#define SEM_MUTEX "/chat_sem_mutex"
#define SEM_FULL "/chat_sem_full"
#define SEM_EMPTY "/chat_sem_empty"
#define SHM_SIZE (sizeof(Message) * 10)  /* Buffer for 10 messages */

/* Function declarations */
int shm_create(void);
int shm_open_existing(void);
void shm_close(int shm_fd);
void shm_unlink_resource(void);
Message* shm_map(int shm_fd);
void shm_unmap(Message *ptr);

sem_t* sem_create_mutex(void);
sem_t* sem_create_full(void);
sem_t* sem_create_empty(void);
sem_t* sem_open_mutex(void);
sem_t* sem_open_full(void);
sem_t* sem_open_empty(void);
void sem_cleanup(void);

void message_init(Message *msg, const char *sender, const char *text);
void message_print(const Message *msg);

#endif /* SHM_UTILS_H */
