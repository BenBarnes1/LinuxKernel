# Chat Application using Shared Memory

This is a Linux IPC (Inter-Process Communication) project implementing a Client-Server Chat application using POSIX Shared Memory and Semaphores.

## Quick Start

### Build

```bash
make all          # Build everything
make server       # Build server only
make client       # Build client only
make test         # Build unit tests
```

### Run Unit Tests

```bash
make run-test
```

### Run the application

**Terminal 1 - Start server:**
```bash
./bin/server
```

**Terminal 2 - Start first client:**
```bash
./bin/client Alice
```

**Terminal 3 - Start second client (optional):**
```bash
./bin/client Bob
```

Type messages in client terminals. Server will display all received messages.

Press **Ctrl+C** to stop any application.

## Project Structure

```
├── src/
│   ├── shm_utils.h       - Shared memory utilities header
│   ├── shm_utils.c       - Shared memory utilities implementation
│   ├── server.c          - Server application
│   └── client.c          - Client application
├── tests/
│   └── test_shm.c        - Unit tests
├── bin/                  - Compiled binaries
├── docs/
│   └── BaoCao_SharedMemory.md  - Detailed report (Vietnamese)
├── Makefile              - Build configuration
└── require.md            - Project requirements
```

## Key Features

- **POSIX Shared Memory**: Fast IPC using mmap
- **Named Semaphores**: Proper synchronization with mutex and counting semaphores
- **Thread-safe**: Race condition prevention
- **Signal Handling**: Graceful shutdown on Ctrl+C
- **Resource Cleanup**: Proper cleanup of IPC resources
- **Unit Tests**: 10 comprehensive tests for message handling
- **Documentation**: Detailed Vietnamese report and comparison with other IPC methods

## Features

### Shared Memory (Bộ nhớ chia sẻ)
- Object name: `/chat_shm`
- Size: 2960 bytes (10 messages × 296 bytes each)
- Access: POSIX mmap()

### Message Structure
```c
struct Message {
    char sender[32];       // Sender name
    char message[256];     // Message content
    int status;            // 0=empty, 1=filled, 2=read
    int msg_id;            // Message ID
};
```

### Synchronization
- **Mutex** (`/chat_sem_mutex`): Critical section protection
- **Full** (`/chat_sem_full`): Number of messages in buffer
- **Empty** (`/chat_sem_empty`): Number of empty slots

## Compilation Flags

```
gcc -Wall -Wextra -std=c99 -g -lrt -lpthread
```

## Files Included

- `src/shm_utils.h` - Public API for shared memory operations
- `src/shm_utils.c` - Implementation of shared memory utilities
- `src/server.c` - Server that creates shared memory and receives messages
- `src/client.c` - Client that connects to shared memory and sends messages
- `tests/test_shm.c` - 10 unit tests for message handling
- `Makefile` - Build configuration with multiple targets
- `docs/BaoCao_SharedMemory.md` - Detailed Vietnamese documentation

## Usage Examples

### Basic Chat

1. Start server (Terminal 1):
```bash
./bin/server
```

2. Start client (Terminal 2):
```bash
./bin/client Alice
[Alice] > Hello Server
[Alice] > How are you?
```

Server output:
```
[Message #1] [Alice]: Hello Server
[Message #2] [Alice]: How are you?
```

### Multiple Clients

1. Start server
2. Start multiple clients in different terminals
3. All clients can send messages simultaneously

### Cleanup

```bash
make clean           # Remove binaries
make cleanup-shm     # Remove shared memory (if stuck)
```

## Troubleshooting

### Issue: "Cannot open shared memory" error
**Solution**: Make sure server is running before starting clients

### Issue: "Resource busy" error
**Solution**: 
```bash
rm /dev/shm/chat_shm
rm /dev/shm/sem.chat_*
```

### Issue: Server crashes or messages disappear
**Possible causes**:
- Race condition in semaphore handling
- Uncaught signals
- Buffer overflow

**Solution**: Check compilation warnings and review sync logic

## Documentation

For detailed information about:
- Shared memory lifecycle
- Synchronization mechanism
- Comparison with Pipes, Message Queues, Sockets
- Architecture and design decisions

See: `docs/BaoCao_SharedMemory.md`

## Testing

Run all unit tests:
```bash
make run-test
```

Tests include:
1. Message initialization
2. Message truncation
3. Structure size validation
4. Message array handling
5. Sender name truncation
6. Buffer overflow prevention
7. Multiple messages
8. Empty message handling
9. NULL pointer handling
10. Status transitions

## Requirements Met

✓ POSIX Shared Memory (shm_open, ftruncate, mmap, munmap)
✓ Named Semaphores for synchronization (sem_open, sem_wait, sem_post)
✓ Fixed-size message structure
✓ Client-Server architecture
✓ Graceful signal handling (SIGINT)
✓ Complete resource cleanup
✓ Compiler flags: -Wall -Wextra -std=c99 -g -lrt -lpthread
✓ Makefile with multiple targets
✓ Unit tests
✓ Comprehensive documentation

## Notes

- All processes must run on the same machine
- Shared memory persists even after process termination (must be explicitly unlinked)
- Semaphores are tied to shared memory lifecycle
- Maximum 10 messages in buffer at any time
- Message size limited to 256 characters
- Sender name limited to 32 characters

## License

Educational project for Linux IPC demonstration.
