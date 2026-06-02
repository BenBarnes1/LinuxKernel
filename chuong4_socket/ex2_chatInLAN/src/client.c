#define _POSIX_C_SOURCE 200809L

#include "chat_utils.h"
#include <signal.h>

static volatile int running = 1;
static int server_socket = -1;
static pthread_t receive_thread_id = 0;
static pthread_t send_thread_id = 0;

void signal_handler(int sig) {
    (void)sig;  /* Suppress unused parameter warning */
    print_info("Shutting down client...");
    running = 0;
}

void *receive_messages(void *arg) {
    (void)arg;  /* Suppress unused parameter warning */
    
    char buffer[BUFFER_SIZE];
    
    while (running) {
        memset(buffer, 0, BUFFER_SIZE);
        ssize_t bytes = recv(server_socket, buffer, BUFFER_SIZE - 1, 0);
        
        if (bytes <= 0) {
            if (bytes == 0) {
                print_info("Server disconnected");
            } else {
                print_error("Failed to receive message");
            }
            running = 0;
            break;
        }
        
        buffer[bytes] = '\0';
        trim_newline(buffer);
        
        if (strcmp(buffer, "exit") == 0) {
            print_info("Server requested disconnection");
            running = 0;
            break;
        }
        
        print_message("SERVER", buffer);
    }
    
    return NULL;
}

void *send_messages(void *arg) {
    (void)arg;  /* Suppress unused parameter warning */
    
    char buffer[BUFFER_SIZE];
    
    while (running) {
        printf("%s[CLIENT]%s ", "\x1b[34m", "\x1b[0m");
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
            print_info("Client requesting disconnection");
            running = 0;
        }
        
        if (send(server_socket, buffer, strlen(buffer), 0) == -1) {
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

void print_usage(const char *program_name) {
    fprintf(stderr, "Usage: %s <server_ip>\n", program_name);
    fprintf(stderr, "Example: %s 192.168.1.100\n", program_name);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        print_error("Missing server IP address");
        print_usage(argv[0]);
        return EXIT_FAILURE;
    }
    
    const char *server_ip = argv[1];
    
    signal(SIGINT, signal_handler);
    signal(SIGTERM, signal_handler);
    
    print_info("=== Chat Client (LAN Mode) ===");
    print_info("Connecting to server at %s:%d...", server_ip, PORT);
    
    /* Create client socket and connect to server */
    server_socket = create_client_socket(server_ip, PORT);
    if (server_socket == -1) {
        print_error("Failed to create client socket");
        return EXIT_FAILURE;
    }
    
    print_info("Starting bidirectional communication...");
    print_info("Type 'exit' to disconnect");
    
    /* Create threads for full-duplex communication */
    if (pthread_create(&receive_thread_id, NULL, receive_messages, NULL) != 0) {
        print_error("Failed to create receive thread");
        cleanup_socket(&server_socket);
        return EXIT_FAILURE;
    }
    
    if (pthread_create(&send_thread_id, NULL, send_messages, NULL) != 0) {
        print_error("Failed to create send thread");
        running = 0;
        cleanup_thread(&receive_thread_id);
        cleanup_socket(&server_socket);
        return EXIT_FAILURE;
    }
    
    /* Wait for both threads to complete */
    pthread_join(receive_thread_id, NULL);
    pthread_join(send_thread_id, NULL);
    
    /* Cleanup */
    cleanup_socket(&server_socket);
    print_info("Client shutdown complete");
    
    return EXIT_SUCCESS;
}
