#define _POSIX_C_SOURCE 200809L

#include "chat_utils.h"
#include <signal.h>

static volatile int running = 1;
static int server_socket = -1;
static int client_socket = -1;
static pthread_t receive_thread_id = 0;
static pthread_t send_thread_id = 0;

void signal_handler(int sig) {
    (void)sig;  /* Suppress unused parameter warning */
    print_info("Shutting down server...");
    running = 0;
}

void *receive_messages(void *arg) {
    (void)arg;  /* Suppress unused parameter warning */
    
    char buffer[BUFFER_SIZE];
    
    while (running) {
        memset(buffer, 0, BUFFER_SIZE);
        ssize_t bytes = recv(client_socket, buffer, BUFFER_SIZE - 1, 0);
        
        if (bytes <= 0) {
            if (bytes == 0) {
                print_info("Client disconnected");
            } else {
                print_error("Failed to receive message");
            }
            running = 0;
            break;
        }
        
        buffer[bytes] = '\0';
        trim_newline(buffer);
        
        if (strcmp(buffer, "exit") == 0) {
            print_info("Client requested disconnection");
            running = 0;
            break;
        }
        
        print_message("CLIENT", buffer);
    }
    
    return NULL;
}

void *send_messages(void *arg) {
    (void)arg;  /* Suppress unused parameter warning */
    
    char buffer[BUFFER_SIZE];
    
    while (running) {
        printf("%s[SERVER]%s ", "\x1b[32m", "\x1b[0m");
        fflush(stdout);
        
        if (fgets(buffer, BUFFER_SIZE, stdin) == NULL) {
            print_error("Failed to read input");
            running = 0;
            break;
        }
        
        trim_newline(buffer);
        
        if (strlen(buffer) == 0) {
            continue;
        }
        
        if (strcmp(buffer, "exit") == 0) {
            print_info("Server requesting disconnection");
            running = 0;
        }
        
        if (send(client_socket, buffer, strlen(buffer), 0) == -1) {
            print_error("Failed to send message");
            running = 0;
            break;
        }
        
        if (strcmp(buffer, "exit") == 0) {
            break;
        }
    }
    
    return NULL;
}

int main(void) {
    signal(SIGINT, signal_handler);
    signal(SIGTERM, signal_handler);
    
    print_info("=== Chat Server (LAN Mode) ===");
    
    /* Create server socket listening on INADDR_ANY (0.0.0.0) */
    server_socket = create_server_socket(PORT);
    if (server_socket == -1) {
        print_error("Failed to create server socket");
        return EXIT_FAILURE;
    }
    
    print_info("Waiting for client connection...");
    
    /* Accept client connection */
    client_socket = accept_client_connection(server_socket);
    if (client_socket == -1) {
        print_error("Failed to accept client");
        cleanup_socket(&server_socket);
        return EXIT_FAILURE;
    }
    
    print_info("Starting bidirectional communication...");
    
    /* Create threads for full-duplex communication */
    if (pthread_create(&receive_thread_id, NULL, receive_messages, NULL) != 0) {
        print_error("Failed to create receive thread");
        cleanup_socket(&client_socket);
        cleanup_socket(&server_socket);
        return EXIT_FAILURE;
    }
    
    if (pthread_create(&send_thread_id, NULL, send_messages, NULL) != 0) {
        print_error("Failed to create send thread");
        running = 0;
        cleanup_thread(&receive_thread_id);
        cleanup_socket(&client_socket);
        cleanup_socket(&server_socket);
        return EXIT_FAILURE;
    }
    
    /* Wait for both threads to complete */
    pthread_join(receive_thread_id, NULL);
    pthread_join(send_thread_id, NULL);
    
    /* Cleanup */
    cleanup_socket(&client_socket);
    cleanup_socket(&server_socket);
    print_info("Server shutdown complete");
    
    return EXIT_SUCCESS;
}
