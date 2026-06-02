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
int client_socket = -1;
int should_exit = 0;
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

/**
 * Thread function to receive messages from client
 */
void* receive_messages(void* arg) {
    char buffer[MAX_BUFFER_SIZE];
    int bytes_received;
    
    while (!should_exit) {
        memset(buffer, 0, MAX_BUFFER_SIZE);
        
        // Receive message from client
        bytes_received = recv(client_socket, buffer, MAX_MESSAGE_LENGTH, 0);
        
        if (bytes_received < 0) {
            perror("recv failed");
            pthread_mutex_lock(&mutex);
            should_exit = 1;
            pthread_mutex_unlock(&mutex);
            break;
        } else if (bytes_received == 0) {
            // Client disconnected
            printf("\n[Client disconnected]\n");
            pthread_mutex_lock(&mutex);
            should_exit = 1;
            pthread_mutex_unlock(&mutex);
            break;
        }
        
        buffer[bytes_received] = '\0';
        remove_newline(buffer);
        
        // Check if client sent exit command
        if (is_exit_command(buffer)) {
            printf("\n[Client: %s]\n", buffer);
            printf("[Connection closed by client]\n");
            pthread_mutex_lock(&mutex);
            should_exit = 1;
            pthread_mutex_unlock(&mutex);
            break;
        }
        
        printf("\n[Client: %s]\n", buffer);
        printf("> ");
        fflush(stdout);
    }
    
    return NULL;
}

/**
 * Thread function to send messages to client (main thread)
 */
void* send_messages(void* arg) {
    char buffer[MAX_BUFFER_SIZE];
    int bytes_sent;
    
    printf("=== Chat Server Started ===\n");
    printf("Waiting for messages. Type 'exit' to quit.\n");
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
        
        // Check if server wants to exit
        if (is_exit_command(buffer)) {
            bytes_sent = send(client_socket, buffer, strlen(buffer), 0);
            if (bytes_sent < 0) {
                perror("send failed");
            }
            printf("[Closing connection...]\n");
            pthread_mutex_lock(&mutex);
            should_exit = 1;
            pthread_mutex_unlock(&mutex);
            break;
        }
        
        // Send message to client
        bytes_sent = send(client_socket, buffer, strlen(buffer), 0);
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
    int server_socket, port;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_addr_len;
    pthread_t recv_thread, send_thread;
    int opt = 1;
    
    port = PORT;
    if (argc > 1) {
        port = atoi(argv[1]);
    }
    
    // Create socket
    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket < 0) {
        perror("socket creation failed");
        exit(EXIT_FAILURE);
    }
    
    // Set socket option to reuse address (prevent "Address already in use" error)
    if (setsockopt(server_socket, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt)) < 0) {
        perror("setsockopt SO_REUSEADDR failed");
        close(server_socket);
        exit(EXIT_FAILURE);
    }
    
    // Prepare server address
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = inet_aton(SERVER_IP, &server_addr.sin_addr) ? 
                                   server_addr.sin_addr.s_addr : INADDR_ANY;
    server_addr.sin_port = htons(port);
    
    // Bind socket
    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind failed");
        close(server_socket);
        exit(EXIT_FAILURE);
    }
    
    // Listen for connections
    if (listen(server_socket, 1) < 0) {
        perror("listen failed");
        close(server_socket);
        exit(EXIT_FAILURE);
    }
    
    printf("Server listening on %s:%d\n", SERVER_IP, port);
    printf("Waiting for client connection...\n");
    
    // Accept connection
    client_addr_len = sizeof(client_addr);
    client_socket = accept(server_socket, (struct sockaddr *)&client_addr, &client_addr_len);
    if (client_socket < 0) {
        perror("accept failed");
        close(server_socket);
        exit(EXIT_FAILURE);
    }
    
    printf("Client connected from %s:%d\n\n", inet_ntoa(client_addr.sin_addr), 
           ntohs(client_addr.sin_port));
    
    // Create threads for receiving and sending
    if (pthread_create(&recv_thread, NULL, receive_messages, NULL) != 0) {
        perror("pthread_create for recv_thread failed");
        close(client_socket);
        close(server_socket);
        exit(EXIT_FAILURE);
    }
    
    if (pthread_create(&send_thread, NULL, send_messages, NULL) != 0) {
        perror("pthread_create for send_thread failed");
        close(client_socket);
        close(server_socket);
        exit(EXIT_FAILURE);
    }
    
    // Wait for both threads to complete
    pthread_join(recv_thread, NULL);
    pthread_join(send_thread, NULL);
    
    // Clean up
    if (client_socket != -1) {
        close(client_socket);
    }
    close(server_socket);
    pthread_mutex_destroy(&mutex);
    
    printf("\nServer closed.\n");
    return EXIT_SUCCESS;
}
