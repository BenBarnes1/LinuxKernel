#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <pthread.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include "chat_utils.h"

// Global variables for thread communication
int server_socket = -1;
int should_exit = 0;
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

/**
 * Thread function to receive messages from server
 */
void* receive_messages(void* arg) {
    char buffer[MAX_BUFFER_SIZE];
    int bytes_received;
    
    while (!should_exit) {
        memset(buffer, 0, MAX_BUFFER_SIZE);
        
        // Receive message from server
        bytes_received = recv(server_socket, buffer, MAX_MESSAGE_LENGTH, 0);
        
        if (bytes_received < 0) {
            perror("recv failed");
            pthread_mutex_lock(&mutex);
            should_exit = 1;
            pthread_mutex_unlock(&mutex);
            break;
        } else if (bytes_received == 0) {
            // Server disconnected
            printf("\n[Server disconnected]\n");
            pthread_mutex_lock(&mutex);
            should_exit = 1;
            pthread_mutex_unlock(&mutex);
            break;
        }
        
        buffer[bytes_received] = '\0';
        remove_newline(buffer);
        
        // Check if server sent exit command
        if (is_exit_command(buffer)) {
            printf("\n[Server: %s]\n", buffer);
            printf("[Connection closed by server]\n");
            pthread_mutex_lock(&mutex);
            should_exit = 1;
            pthread_mutex_unlock(&mutex);
            break;
        }
        
        printf("\n[Server: %s]\n", buffer);
        printf("> ");
        fflush(stdout);
    }
    
    return NULL;
}

/**
 * Thread function to send messages to server (main thread)
 */
void* send_messages(void* arg) {
    char buffer[MAX_BUFFER_SIZE];
    int bytes_sent;
    
    printf("=== Chat Client Started ===\n");
    printf("Connected to server. Type 'exit' to quit.\n");
    printf("> ");
    fflush(stdout);
    
    while (!should_exit) {
        memset(buffer, 0, MAX_BUFFER_SIZE);
        
        // Read from stdin using fgets (safe from buffer overflow)
        if (fgets(buffer, MAX_BUFFER_SIZE, stdin) == NULL) {
            perror("fgets failed");
            pthread_mutex_lock(&mutex);
            should_exit = 1;
            pthread_mutex_unlock(&mutex);
            break;
        }
        
        remove_newline(buffer);
        
        // Validate message
        int validation = validate_message(buffer);
        if (validation == 0) {
            printf("Error: Empty message\n");
            printf("> ");
            fflush(stdout);
            continue;
        } else if (validation == -1) {
            printf("Error: Message too long (max %d characters)\n", MAX_MESSAGE_LENGTH);
            printf("> ");
            fflush(stdout);
            continue;
        }
        
        // Check if client wants to exit
        if (is_exit_command(buffer)) {
            bytes_sent = send(server_socket, buffer, strlen(buffer), 0);
            if (bytes_sent < 0) {
                perror("send failed");
            }
            printf("[Closing connection...]\n");
            pthread_mutex_lock(&mutex);
            should_exit = 1;
            pthread_mutex_unlock(&mutex);
            break;
        }
        
        // Send message to server
        bytes_sent = send(server_socket, buffer, strlen(buffer), 0);
        if (bytes_sent < 0) {
            perror("send failed");
            pthread_mutex_lock(&mutex);
            should_exit = 1;
            pthread_mutex_unlock(&mutex);
            break;
        }
        
        printf("> ");
        fflush(stdout);
    }
    
    return NULL;
}

int main(int argc, char *argv[]) {
    struct sockaddr_in server_addr;
    pthread_t recv_thread, send_thread;
    const char *server_ip;
    int port;
    
    server_ip = SERVER_IP;
    port = PORT;
    
    if (argc > 1) {
        server_ip = argv[1];
    }
    if (argc > 2) {
        port = atoi(argv[2]);
    }
    
    // Create socket
    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket < 0) {
        perror("socket creation failed");
        exit(EXIT_FAILURE);
    }
    
    // Prepare server address
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(port);
    
    // Convert IP string to binary form
    if (inet_pton(AF_INET, server_ip, &server_addr.sin_addr) <= 0) {
        perror("inet_pton failed");
        close(server_socket);
        exit(EXIT_FAILURE);
    }
    
    // Connect to server
    printf("Connecting to %s:%d...\n", server_ip, port);
    if (connect(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("connect failed");
        close(server_socket);
        exit(EXIT_FAILURE);
    }
    
    printf("Connected to server!\n\n");
    
    // Create threads for receiving and sending
    if (pthread_create(&recv_thread, NULL, receive_messages, NULL) != 0) {
        perror("pthread_create for recv_thread failed");
        close(server_socket);
        exit(EXIT_FAILURE);
    }
    
    if (pthread_create(&send_thread, NULL, send_messages, NULL) != 0) {
        perror("pthread_create for send_thread failed");
        close(server_socket);
        exit(EXIT_FAILURE);
    }
    
    // Wait for both threads to complete
    pthread_join(recv_thread, NULL);
    pthread_join(send_thread, NULL);
    
    // Clean up
    if (server_socket != -1) {
        close(server_socket);
    }
    pthread_mutex_destroy(&mutex);
    
    printf("\nClient closed.\n");
    return EXIT_SUCCESS;
}
