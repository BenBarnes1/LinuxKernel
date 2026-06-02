#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <errno.h>
#include "file_utils.h"

#define DEFAULT_PORT 9999
#define DEFAULT_HOST "127.0.0.1"

/**
 * Connect to receiver server
 */
int connect_to_receiver(const char *host, uint16_t port) {
    int sock;
    struct sockaddr_in server_addr;
    struct in_addr addr;

    /* Create socket */
    sock = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (sock == -1) {
        fprintf(stderr, "Error: socket() failed: %s\n", strerror(errno));
        return -1;
    }

    /* Parse IP address */
    if (inet_pton(AF_INET, host, &addr) != 1) {
        fprintf(stderr, "Error: invalid IP address: %s\n", host);
        close(sock);
        return -1;
    }

    /* Connect to server */
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr = addr;
    server_addr.sin_port = htons(port);

    if (connect(sock, (struct sockaddr *)&server_addr,
                sizeof(server_addr)) == -1) {
        fprintf(stderr, "Error: connect() failed to %s:%u: %s\n",
                host, port, strerror(errno));
        close(sock);
        return -1;
    }

    printf("Connected to receiver at %s:%u\n", host, port);
    return sock;
}

/**
 * Main sender client
 */
int main(int argc, char *argv[]) {
    const char *host = DEFAULT_HOST;
    uint16_t port = DEFAULT_PORT;
    const char *filepath = NULL;
    int sock;
    off_t bytes_sent;

    /* Parse command line arguments */
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <filepath> [receiver_ip] [port]\n", argv[0]);
        fprintf(stderr, "  filepath:    Path to file to send\n");
        fprintf(stderr, "  receiver_ip: IP address of receiver (default: %s)\n",
                DEFAULT_HOST);
        fprintf(stderr, "  port:        Port of receiver (default: %d)\n",
                DEFAULT_PORT);
        fprintf(stderr, "\nExample: %s /home/user/image.jpg 192.168.1.100 9999\n",
                argv[0]);
        return EXIT_FAILURE;
    }

    filepath = argv[1];

    if (argc >= 3) {
        host = argv[2];
    }

    if (argc >= 4) {
        port = (uint16_t)atoi(argv[3]);
        if (port == 0) {
            fprintf(stderr, "Error: invalid port number\n");
            return EXIT_FAILURE;
        }
    }

    /* Verify file exists and is readable */
    if (get_file_size(filepath) == -1) {
        return EXIT_FAILURE;
    }

    printf("File Transfer Client\n");
    printf("====================\n");
    printf("File: %s\n", filepath);
    printf("Receiver: %s:%u\n\n", host, port);

    /* Connect to receiver */
    sock = connect_to_receiver(host, port);
    if (sock == -1) {
        return EXIT_FAILURE;
    }

    /* Send file header */
    if (send_file_header(sock, filepath) == -1) {
        fprintf(stderr, "Failed to send file header\n");
        close(sock);
        return EXIT_FAILURE;
    }

    /* Send file data */
    bytes_sent = send_file_data(sock, filepath);
    if (bytes_sent == -1) {
        fprintf(stderr, "Failed to send file data\n");
        close(sock);
        return EXIT_FAILURE;
    }

    printf("\nFile transfer successful!\n");
    printf("Total bytes sent: %ld\n", (long)bytes_sent);

    /* Clean up */
    close(sock);
    printf("Connection closed\n");

    return EXIT_SUCCESS;
}
