#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <errno.h>
#include <signal.h>
#include "file_utils.h"

#define DEFAULT_PORT 9999
#define BACKLOG 5
#define RECEIVED_DIR "./received_files"

volatile int running = 1;

/**
 * Signal handler for graceful shutdown
 */
void handle_signal(int sig) {
    (void)sig;  /* Suppress unused parameter warning */
    printf("\nShutting down receiver...\n");
    running = 0;
}

/**
 * Handle single client connection
 */
void handle_client(int client_sock, struct sockaddr_in *client_addr) {
    FileHeader header;
    off_t bytes_received;
    char output_filename[MAX_FILENAME + 64];
    char client_ip[INET_ADDRSTRLEN];
    uint16_t client_port;

    inet_ntop(AF_INET, &client_addr->sin_addr, client_ip, INET_ADDRSTRLEN);
    client_port = ntohs(client_addr->sin_port);

    printf("\n=== New client connected ===\n");
    printf("Client IP: %s:%u\n", client_ip, client_port);

    /* Receive file header */
    if (recv_file_header(client_sock, &header) == -1) {
        fprintf(stderr, "Failed to receive file header\n");
        close(client_sock);
        return;
    }

    /* Construct output filename */
    snprintf(output_filename, sizeof(output_filename), "%s/%s",
             RECEIVED_DIR, header.filename);

    printf("Receiving file to: %s\n", output_filename);

    /* Receive file data */
    bytes_received = recv_file_data(client_sock, output_filename, header.file_size);
    if (bytes_received == -1) {
        fprintf(stderr, "Failed to receive file data\n");
        close(client_sock);
        return;
    }

    /* Verify checksum */
    uint32_t received_checksum = calculate_checksum(output_filename);
    if (received_checksum == header.checksum) {
        printf("✓ Checksum verification PASSED (0x%08x)\n", received_checksum);
    } else {
        fprintf(stderr, "✗ Checksum verification FAILED\n");
        fprintf(stderr, "  Expected: 0x%08x\n", header.checksum);
        fprintf(stderr, "  Got:      0x%08x\n", received_checksum);
    }

    if (bytes_received != header.file_size) {
        fprintf(stderr, "Warning: size mismatch - expected %ld, got %ld\n",
                (long)header.file_size, (long)bytes_received);
    } else {
        printf("✓ File size verification PASSED (%ld bytes)\n",
               (long)bytes_received);
    }

    printf("=== File transfer complete ===\n\n");
    close(client_sock);
}

/**
 * Create received_files directory if needed
 */
int ensure_directory(const char *dirname) {
    struct stat st;

    if (stat(dirname, &st) == -1) {
        if (mkdir(dirname, 0755) == -1) {
            fprintf(stderr, "Error: cannot create directory '%s': %s\n",
                    dirname, strerror(errno));
            return -1;
        }
        printf("Created directory: %s\n", dirname);
    } else if (!S_ISDIR(st.st_mode)) {
        fprintf(stderr, "Error: '%s' exists but is not a directory\n", dirname);
        return -1;
    }

    return 0;
}

/**
 * Main receiver server loop
 */
int main(int argc, char *argv[]) {
    int server_sock;
    int client_sock;
    struct sockaddr_in server_addr;
    struct sockaddr_in client_addr;
    socklen_t client_addr_len;
    uint16_t port = DEFAULT_PORT;
    int reuse_addr_flag = 1;

    /* Parse command line arguments */
    if (argc > 1) {
        port = (uint16_t)atoi(argv[1]);
        if (port == 0) {
            fprintf(stderr, "Usage: %s [port]\n", argv[0]);
            fprintf(stderr, "Default port: %d\n", DEFAULT_PORT);
            return EXIT_FAILURE;
        }
    }

    /* Ensure received_files directory exists */
    if (ensure_directory(RECEIVED_DIR) == -1) {
        return EXIT_FAILURE;
    }

    /* Set up signal handler for graceful shutdown */
    signal(SIGINT, handle_signal);
    signal(SIGTERM, handle_signal);

    /* Create listening socket */
    server_sock = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (server_sock == -1) {
        fprintf(stderr, "Error: socket() failed: %s\n", strerror(errno));
        return EXIT_FAILURE;
    }

    /* Set SO_REUSEADDR to allow quick restart */
    if (setsockopt(server_sock, SOL_SOCKET, SO_REUSEADDR,
                   &reuse_addr_flag, sizeof(reuse_addr_flag)) == -1) {
        fprintf(stderr, "Error: setsockopt(SO_REUSEADDR) failed: %s\n",
                strerror(errno));
        close(server_sock);
        return EXIT_FAILURE;
    }

    /* Bind to port */
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);
    server_addr.sin_port = htons(port);

    if (bind(server_sock, (struct sockaddr *)&server_addr,
             sizeof(server_addr)) == -1) {
        fprintf(stderr, "Error: bind() failed on port %u: %s\n",
                port, strerror(errno));
        close(server_sock);
        return EXIT_FAILURE;
    }

    printf("Receiver server bound to port %u\n", port);

    /* Listen for connections */
    if (listen(server_sock, BACKLOG) == -1) {
        fprintf(stderr, "Error: listen() failed: %s\n", strerror(errno));
        close(server_sock);
        return EXIT_FAILURE;
    }

    printf("Listening for incoming connections...\n");
    printf("Press Ctrl+C to shutdown\n\n");

    /* Main server loop */
    while (running) {
        client_addr_len = sizeof(client_addr);

        /* Accept incoming connection */
        client_sock = accept(server_sock, (struct sockaddr *)&client_addr,
                             &client_addr_len);

        if (client_sock == -1) {
            if (!running) {
                /* Interrupted by signal */
                break;
            }
            fprintf(stderr, "Error: accept() failed: %s\n", strerror(errno));
            continue;
        }

        /* Handle client - single threaded for simplicity */
        handle_client(client_sock, &client_addr);
    }

    /* Clean up */
    close(server_sock);
    printf("Receiver server closed\n");
    return EXIT_SUCCESS;
}
