#include "file_utils.h"
#include <sys/socket.h>
#include <arpa/inet.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <sys/stat.h>
#include <libgen.h>

#define HEADER_SIZE sizeof(FileHeader)

/**
 * Calculate simple XOR checksum of file
 */
uint32_t calculate_checksum(const char *filename) {
    FILE *fp = NULL;
    unsigned char buffer[CHUNK_SIZE];
    size_t nread = 0;
    uint32_t checksum = 0;

    if (filename == NULL) {
        fprintf(stderr, "Error: filename is NULL\n");
        return 0;
    }

    fp = fopen(filename, "rb");
    if (fp == NULL) {
        fprintf(stderr, "Error: cannot open file '%s' for checksum: %s\n",
                filename, strerror(errno));
        return 0;
    }

    while ((nread = fread(buffer, 1, CHUNK_SIZE, fp)) > 0) {
        for (size_t i = 0; i < nread; i++) {
            checksum ^= buffer[i];
        }
    }

    if (ferror(fp)) {
        fprintf(stderr, "Error: fread() failed for checksum: %s\n", strerror(errno));
        fclose(fp);
        return 0;
    }

    fclose(fp);
    return checksum;
}

/**
 * Get file size in bytes
 */
off_t get_file_size(const char *filename) {
    struct stat st;

    if (filename == NULL) {
        fprintf(stderr, "Error: filename is NULL\n");
        return -1;
    }

    if (stat(filename, &st) == -1) {
        fprintf(stderr, "Error: cannot stat file '%s': %s\n",
                filename, strerror(errno));
        return -1;
    }

    if (!S_ISREG(st.st_mode)) {
        fprintf(stderr, "Error: '%s' is not a regular file\n", filename);
        return -1;
    }

    return st.st_size;
}

/**
 * Extract filename from full path
 */
static const char* get_basename(const char *path) {
    const char *name = strrchr(path, '/');
    return name ? name + 1 : path;
}

/**
 * Send file metadata header over socket
 */
int send_file_header(int sockfd, const char *filename) {
    FileHeader header;
    off_t file_size;
    ssize_t nwritten;

    if (filename == NULL || sockfd < 0) {
        fprintf(stderr, "Error: invalid parameters to send_file_header\n");
        return -1;
    }

    /* Get file size */
    file_size = get_file_size(filename);
    if (file_size == -1) {
        return -1;
    }

    /* Prepare header */
    memset(&header, 0, HEADER_SIZE);
    header.version = htonl(PROTOCOL_VERSION);
    header.file_size = (uint32_t)htonl((uint32_t)file_size); /* For demo, limit to 4GB */
    strncpy(header.filename, get_basename(filename), MAX_FILENAME - 1);
    header.filename[MAX_FILENAME - 1] = '\0';
    header.checksum = htonl(calculate_checksum(filename));

    /* Send header */
    nwritten = send(sockfd, &header, HEADER_SIZE, 0);
    if (nwritten == -1) {
        fprintf(stderr, "Error: send() failed for header: %s\n", strerror(errno));
        return -1;
    }

    if (nwritten != HEADER_SIZE) {
        fprintf(stderr, "Error: send() wrote %zd bytes instead of %zu\n",
                nwritten, HEADER_SIZE);
        return -1;
    }

    printf("Header sent: filename='%s', size=%ld bytes, checksum=0x%08x\n",
           header.filename, (long)file_size, ntohl(header.checksum));

    return 0;
}

/**
 * Receive file metadata header from socket
 */
int recv_file_header(int sockfd, FileHeader *header) {
    ssize_t nread;
    unsigned char buffer[HEADER_SIZE];

    if (sockfd < 0 || header == NULL) {
        fprintf(stderr, "Error: invalid parameters to recv_file_header\n");
        return -1;
    }

    memset(buffer, 0, HEADER_SIZE);

    /* Receive complete header */
    nread = recv(sockfd, buffer, HEADER_SIZE, MSG_WAITALL);
    if (nread == -1) {
        fprintf(stderr, "Error: recv() failed for header: %s\n", strerror(errno));
        return -1;
    }

    if (nread == 0) {
        fprintf(stderr, "Error: connection closed before header received\n");
        return -1;
    }

    if (nread != HEADER_SIZE) {
        fprintf(stderr, "Error: recv() returned %zd bytes instead of %zu\n",
                nread, HEADER_SIZE);
        return -1;
    }

    /* Copy and convert network byte order */
    memcpy(header, buffer, HEADER_SIZE);
    header->version = ntohl(header->version);
    header->file_size = ntohl(header->file_size);
    header->checksum = ntohl(header->checksum);
    header->filename[MAX_FILENAME - 1] = '\0';

    if (header->version != PROTOCOL_VERSION) {
        fprintf(stderr, "Error: protocol version mismatch: got %u, expected %u\n",
                header->version, PROTOCOL_VERSION);
        return -1;
    }

    printf("Header received: filename='%s', size=%ld bytes, checksum=0x%08x\n",
           header->filename, (long)header->file_size, header->checksum);

    return 0;
}

/**
 * Send file data in chunks over socket
 */
off_t send_file_data(int sockfd, const char *filename) {
    FILE *fp = NULL;
    unsigned char buffer[CHUNK_SIZE];
    size_t nread;
    ssize_t nwritten;
    off_t total_sent = 0;

    if (filename == NULL || sockfd < 0) {
        fprintf(stderr, "Error: invalid parameters to send_file_data\n");
        return -1;
    }

    fp = fopen(filename, "rb");
    if (fp == NULL) {
        fprintf(stderr, "Error: cannot open file '%s' for reading: %s\n",
                filename, strerror(errno));
        return -1;
    }

    printf("Starting file transmission...\n");

    while ((nread = fread(buffer, 1, CHUNK_SIZE, fp)) > 0) {
        nwritten = send(sockfd, buffer, nread, 0);

        if (nwritten == -1) {
            fprintf(stderr, "Error: send() failed at offset %ld: %s\n",
                    (long)total_sent, strerror(errno));
            fclose(fp);
            return -1;
        }

        if ((size_t)nwritten != nread) {
            fprintf(stderr, "Error: send() wrote %zd bytes instead of %zu\n",
                    nwritten, nread);
            fclose(fp);
            return -1;
        }

        total_sent += nwritten;
        if (total_sent % (CHUNK_SIZE * 10) == 0) {
            printf("  Sent %ld bytes...\n", (long)total_sent);
        }
    }

    if (ferror(fp)) {
        fprintf(stderr, "Error: fread() failed during transmission: %s\n",
                strerror(errno));
        fclose(fp);
        return -1;
    }

    fclose(fp);
    printf("File transmission complete: %ld bytes sent\n", (long)total_sent);
    return total_sent;
}

/**
 * Receive file data in chunks from socket
 */
off_t recv_file_data(int sockfd, const char *filename, off_t file_size) {
    FILE *fp = NULL;
    unsigned char buffer[CHUNK_SIZE];
    ssize_t nread;
    size_t nwritten;
    off_t total_recv = 0;
    size_t to_recv;

    if (filename == NULL || sockfd < 0 || file_size < 0) {
        fprintf(stderr, "Error: invalid parameters to recv_file_data\n");
        return -1;
    }

    fp = fopen(filename, "wb");
    if (fp == NULL) {
        fprintf(stderr, "Error: cannot open file '%s' for writing: %s\n",
                filename, strerror(errno));
        return -1;
    }

    printf("Starting file reception...\n");

    while (total_recv < file_size) {
        /* Calculate remaining bytes to receive */
        to_recv = (file_size - total_recv) > CHUNK_SIZE
                  ? CHUNK_SIZE
                  : (size_t)(file_size - total_recv);

        nread = recv(sockfd, buffer, to_recv, 0);

        if (nread == -1) {
            fprintf(stderr, "Error: recv() failed at offset %ld: %s\n",
                    (long)total_recv, strerror(errno));
            fclose(fp);
            return -1;
        }

        if (nread == 0) {
            fprintf(stderr, "Error: connection closed after %ld bytes (expected %ld)\n",
                    (long)total_recv, (long)file_size);
            fclose(fp);
            return -1;
        }

        nwritten = fwrite(buffer, 1, (size_t)nread, fp);
        if (nwritten != (size_t)nread) {
            fprintf(stderr, "Error: fwrite() wrote %zu bytes instead of %zd\n",
                    nwritten, nread);
            fclose(fp);
            return -1;
        }

        total_recv += nread;
        if (total_recv % (CHUNK_SIZE * 10) == 0) {
            printf("  Received %ld bytes...\n", (long)total_recv);
        }
    }

    if (fflush(fp) == EOF) {
        fprintf(stderr, "Error: fflush() failed: %s\n", strerror(errno));
        fclose(fp);
        return -1;
    }

    fclose(fp);
    printf("File reception complete: %ld bytes received\n", (long)total_recv);
    return total_recv;
}

/**
 * Print protocol error message with context
 */
void print_transfer_error(const char *context, const char *operation) {
    if (context != NULL && operation != NULL) {
        fprintf(stderr, "Error: %s operation failed in %s: %s\n",
                operation, context, strerror(errno));
    }
}
