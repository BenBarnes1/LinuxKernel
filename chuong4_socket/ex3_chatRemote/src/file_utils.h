#ifndef FILE_UTILS_H
#define FILE_UTILS_H

#include <stdio.h>
#include <sys/types.h>
#include <stdint.h>
#include <sys/stat.h>

#define CHUNK_SIZE 4096
#define MAX_FILENAME 256
#define PROTOCOL_VERSION 1

/* Protocol frame for file transfer */
typedef struct {
    uint32_t version;           /* Protocol version */
    char filename[MAX_FILENAME];/* Filename */
    off_t file_size;            /* Total file size */
    uint32_t checksum;          /* Simple checksum (XOR) */
} FileHeader;

/**
 * Send file metadata header over socket
 * @param sockfd: Socket file descriptor
 * @param filename: Path to file to send
 * @return: 0 on success, -1 on error
 */
int send_file_header(int sockfd, const char *filename);

/**
 * Receive file metadata header from socket
 * @param sockfd: Socket file descriptor
 * @param header: Pointer to FileHeader struct to fill
 * @return: 0 on success, -1 on error
 */
int recv_file_header(int sockfd, FileHeader *header);

/**
 * Send file data in chunks over socket
 * @param sockfd: Socket file descriptor
 * @param filename: Path to file to send
 * @return: Number of bytes sent on success, -1 on error
 */
off_t send_file_data(int sockfd, const char *filename);

/**
 * Receive file data in chunks from socket
 * @param sockfd: Socket file descriptor
 * @param filename: Path where to save received file
 * @param file_size: Expected file size
 * @return: Number of bytes received on success, -1 on error
 */
off_t recv_file_data(int sockfd, const char *filename, off_t file_size);

/**
 * Calculate simple XOR checksum of file
 * @param filename: Path to file
 * @return: Checksum value, 0 on error
 */
uint32_t calculate_checksum(const char *filename);

/**
 * Get file size in bytes
 * @param filename: Path to file
 * @return: File size, -1 on error
 */
off_t get_file_size(const char *filename);

/**
 * Print protocol error message with context
 * @param context: String describing where error occurred
 * @param operation: "recv" or "send"
 */
void print_transfer_error(const char *context, const char *operation);

#endif /* FILE_UTILS_H */
