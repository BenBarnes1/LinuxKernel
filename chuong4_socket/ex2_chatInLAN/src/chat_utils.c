#define _POSIX_C_SOURCE 200809L

#include "chat_utils.h"
#include <stdarg.h>
#include <ctype.h>

/* ANSI color codes for terminal output */
#define GREEN   "\x1b[32m"
#define RED     "\x1b[31m"
#define YELLOW  "\x1b[33m"
#define BLUE    "\x1b[34m"
#define RESET   "\x1b[0m"

void print_info(const char *format, ...) {
    va_list args;
    printf("%s[INFO]%s ", GREEN, RESET);
    va_start(args, format);
    vprintf(format, args);
    va_end(args);
    printf("\n");
}

void print_error(const char *format, ...) {
    va_list args;
    fprintf(stderr, "%s[ERROR]%s ", RED, RESET);
    va_start(args, format);
    vfprintf(stderr, format, args);
    va_end(args);
    fprintf(stderr, "\n");
}

void print_message(const char *sender, const char *message) {
    printf("%s<%s>%s %s\n", BLUE, sender, RESET, message);
}

int create_server_socket(int port) {
    int server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket == -1) {
        print_error("Failed to create socket");
        return -1;
    }

    /* Enable address reuse */
    int opt = 1;
    if (setsockopt(server_socket, SOL_SOCKET, SO_REUSEADDR, 
                   &opt, sizeof(opt)) == -1) {
        print_error("Failed to set SO_REUSEADDR");
        close(server_socket);
        return -1;
    }

    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);  /* Accept from any IP */
    server_addr.sin_port = htons(port);

    if (bind(server_socket, (struct sockaddr *)&server_addr,
             sizeof(server_addr)) == -1) {
        print_error("Failed to bind to port %d", port);
        close(server_socket);
        return -1;
    }

    if (listen(server_socket, BACKLOG) == -1) {
        print_error("Failed to listen on socket");
        close(server_socket);
        return -1;
    }

    print_info("Server listening on 0.0.0.0:%d (INADDR_ANY)", port);
    return server_socket;
}

int create_client_socket(const char *server_ip, int port) {
    if (!is_valid_ip(server_ip)) {
        print_error("Invalid IP address: %s", server_ip);
        return -1;
    }

    int client_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (client_socket == -1) {
        print_error("Failed to create socket");
        return -1;
    }

    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(port);

    /* Use inet_pton instead of inet_aton (more standard) */
    if (inet_pton(AF_INET, server_ip, &server_addr.sin_addr) <= 0) {
        print_error("Invalid IP address format: %s", server_ip);
        close(client_socket);
        return -1;
    }

    if (connect(client_socket, (struct sockaddr *)&server_addr,
                sizeof(server_addr)) == -1) {
        print_error("Failed to connect to %s:%d", server_ip, port);
        close(client_socket);
        return -1;
    }

    print_info("Connected to server at %s:%d", server_ip, port);
    return client_socket;
}

int accept_client_connection(int server_socket) {
    struct sockaddr_in client_addr;
    socklen_t addr_len = sizeof(client_addr);

    int client_socket = accept(server_socket, 
                               (struct sockaddr *)&client_addr,
                               &addr_len);
    if (client_socket == -1) {
        print_error("Failed to accept client connection");
        return -1;
    }

    char client_ip[INET_ADDRSTRLEN];
    inet_ntop(AF_INET, &client_addr.sin_addr, client_ip, INET_ADDRSTRLEN);
    print_info("Client connected from %s:%d", client_ip, 
               ntohs(client_addr.sin_port));

    return client_socket;
}

void trim_newline(char *str) {
    if (str == NULL) return;
    size_t len = strlen(str);
    if (len > 0 && str[len - 1] == '\n') {
        str[len - 1] = '\0';
    }
}

int is_valid_ip(const char *ip_addr) {
    if (ip_addr == NULL || strlen(ip_addr) == 0) return 0;
    
    struct in_addr test_addr;
    return inet_pton(AF_INET, ip_addr, &test_addr) == 1;
}

void cleanup_socket(int *socket_fd) {
    if (socket_fd != NULL && *socket_fd != -1) {
        if (shutdown(*socket_fd, SHUT_RDWR) == -1) {
            perror("shutdown");
        }
        if (close(*socket_fd) == -1) {
            perror("close");
        }
        *socket_fd = -1;
        print_info("Socket closed and cleaned up");
    }
}

void cleanup_thread(pthread_t *thread_id) {
    if (thread_id != NULL && *thread_id != 0) {
        pthread_join(*thread_id, NULL);
        *thread_id = 0;
    }
}
