#define _POSIX_C_SOURCE 200809L

#include "ipc_utils.h"
#include <errno.h>
#include <fcntl.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/select.h>
#include <sys/time.h>
#include <termios.h>
#include <unistd.h>

static ChatBuffer *chat_buffer = NULL;
static int shared_fd = -1;
static sem_t *ipc_sem = NULL;
static volatile sig_atomic_t keep_running = 1;

static void handle_sigint(int signum) {
    (void)signum;
    keep_running = 0;
}

static int install_signal_handler(void) {
    struct sigaction action;
    memset(&action, 0, sizeof(action));
    action.sa_handler = handle_sigint;
    action.sa_flags = 0;
    if (sigemptyset(&action.sa_mask) < 0) {
        return -1;
    }
    return sigaction(SIGINT, &action, NULL);
}

static void safe_cleanup(void) {
    if (chat_buffer != NULL) {
        dump_chat_history(chat_buffer, CHAT_HISTORY_FILE);
    }
    if (ipc_sem != NULL) {
        close_ipc_semaphore(ipc_sem, 1);
        ipc_sem = NULL;
    }
    if (chat_buffer != NULL) {
        cleanup_shared_memory(shared_fd, chat_buffer, sizeof(ChatBuffer));
        chat_buffer = NULL;
        shared_fd = -1;
    }
}

static void append_message(const char *sender, const char *text) {
    ChatMessage msg;
    pack_message(sender, text, &msg);

    if (sem_wait(ipc_sem) < 0) {
        perror("sem_wait");
        return;
    }

    size_t index = chat_buffer->write_index;
    chat_buffer->messages[index] = msg;
    chat_buffer->write_index = (index + 1) % CHAT_BUFFER_SIZE;
    if (chat_buffer->write_index == chat_buffer->read_index) {
        chat_buffer->read_index = (chat_buffer->read_index + 1) % CHAT_BUFFER_SIZE;
    }

    if (sem_post(ipc_sem) < 0) {
        perror("sem_post");
    }
}

static void print_new_messages(void) {
    if (sem_wait(ipc_sem) < 0) {
        perror("sem_wait");
        return;
    }

    for (size_t i = 0; i < CHAT_BUFFER_SIZE; i++) {
        ChatMessage *msg = &chat_buffer->messages[i];
        if (msg->is_new && msg->sender[0] != '\0') {
            printf("%s: %s\n", msg->sender, msg->message);
            msg->is_new = 0;
        }
    }

    if (sem_post(ipc_sem) < 0) {
        perror("sem_post");
    }
}

int main(void) {
    if (install_signal_handler() < 0) {
        perror("sigaction");
        return EXIT_FAILURE;
    }

    if (init_shared_memory(IPC_FILE_PATH, 1, &shared_fd, &chat_buffer) < 0) {
        perror("init_shared_memory");
        return EXIT_FAILURE;
    }

    ipc_sem = open_ipc_semaphore(1);
    if (ipc_sem == SEM_FAILED) {
        perror("sem_open");
        safe_cleanup();
        return EXIT_FAILURE;
    }

    printf("Server started. Type messages and press Enter. Press Ctrl+C to exit.\n");

    while (keep_running) {
        fd_set read_fds;
        FD_ZERO(&read_fds);
        FD_SET(STDIN_FILENO, &read_fds);
        struct timeval timeout = {1, 0};

        int ready = select(STDIN_FILENO + 1, &read_fds, NULL, NULL, &timeout);
        if (ready < 0) {
            if (errno == EINTR) {
                continue;
            }
            perror("select");
            break;
        }

        if (ready == 0) {
            print_new_messages();
            continue;
        }

        if (FD_ISSET(STDIN_FILENO, &read_fds)) {
            char line[CHAT_MESSAGE_LEN];
            if (fgets(line, sizeof(line), stdin) == NULL) {
                break;
            }
            line[strcspn(line, "\n")] = '\0';
            if (strcmp(line, "/exit") == 0) {
                break;
            }
            append_message("Server", line);
        }
    }

    printf("Shutting down server, saving history to %s...\n", CHAT_HISTORY_FILE);
    safe_cleanup();
    return EXIT_SUCCESS;
}
