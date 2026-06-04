# Báo cáo: Giao tiếp liên tiến trình (IPC) sử dụng Shared Memory

## Mục lục
1. [Giới thiệu](#giới-thiệu)
2. [Kiến trúc dự án](#kiến-trúc-dự-án)
3. [Cơ chế Shared Memory](#cơ-chế-shared-memory)
4. [Cơ chế Đồng bộ hóa](#cơ-chế-đồng-bộ-hóa)
5. [So sánh với các phương pháp IPC khác](#so-sánh-với-các-phương-pháp-ipc-khác)
6. [Hướng dẫn sử dụng](#hướng-dẫn-sử-dụng)
7. [Vòng đời Shared Memory](#vòng-đời-shared-memory)

---

## Giới thiệu

Đây là một ứng dụng Chat Client-Server sử dụng **Shared Memory (Bộ nhớ chia sẻ)** để giao tiếp liên tiến trình trên cùng một máy Linux. Shared Memory là một trong những phương pháp IPC nhanh nhất vì các tiến trình truy cập trực tiếp vào vùng nhớ chung mà không cần sao chép dữ liệu.

---

## Kiến trúc dự án

### Cấu trúc thư mục
```
ex2_chatShareMemory/
├── src/
│   ├── shm_utils.h         # Header file định nghĩa struct Message và hàm tiện ích
│   ├── shm_utils.c         # Triển khai các hàm xử lý Shared Memory
│   ├── server.c            # Chương trình Server
│   └── client.c            # Chương trình Client
├── tests/
│   └── test_shm.c          # Unit tests
├── bin/                    # Thư mục chứa binary sau khi compile
├── docs/
│   └── BaoCao_SharedMemory.md  # File báo cáo này
├── Makefile                # Build file
└── require.md              # Yêu cầu dự án
```

### Message Structure (Cấu trúc tin nhắn)
```c
typedef struct {
    char sender[32];       /* Tên người gửi (tối đa 31 ký tự + null terminator) */
    char message[256];     /* Nội dung tin nhắn (tối đa 255 ký tự + null terminator) */
    int status;            /* Trạng thái: 0=trống, 1=có tin, 2=đã đọc */
    int msg_id;            /* ID của tin nhắn */
} Message;
```

Kích thước cấu trúc: 32 + 256 + 4 + 4 = 296 bytes
Buffer: 10 messages × 296 bytes = 2960 bytes

---

## Cơ chế Shared Memory

### 1. Phương pháp POSIX được sử dụng

Dự án sử dụng POSIX Shared Memory với các hàm:

- **`shm_open()`**: Tạo hoặc mở một đối tượng shared memory
  ```c
  int shm_fd = shm_open("/chat_shm", O_CREAT | O_RDWR, S_IRUSR | S_IWUSR);
  ```

- **`ftruncate()`**: Cấp phát kích thước cho shared memory
  ```c
  ftruncate(shm_fd, SHM_SIZE);  /* Cấp phát 2960 bytes */
  ```

- **`mmap()`**: Ánh xạ shared memory vào không gian địa chỉ của tiến trình
  ```c
  Message *ptr = mmap(NULL, SHM_SIZE, PROT_READ | PROT_WRITE, 
                       MAP_SHARED, shm_fd, 0);
  ```

- **`munmap()`**: Hủy ánh xạ shared memory
  ```c
  munmap(ptr, SHM_SIZE);
  ```

- **`shm_unlink()`**: Xóa shared memory khỏi hệ thống
  ```c
  shm_unlink("/chat_shm");
  ```

### 2. Quy trình khởi tạo

#### Server:
1. Gọi `shm_open()` với flag `O_CREAT` để tạo shared memory mới
2. Gọi `ftruncate()` để cấp phát kích thước
3. Gọi `mmap()` để ánh xạ vào không gian địa chỉ
4. Khởi tạo buffer (set tất cả status = 0)

#### Client:
1. Gọi `shm_open()` mà không có flag `O_CREAT` để mở existing shared memory
2. Gọi `mmap()` để ánh xạ cùng một vùng nhớ
3. Bây giờ cả client và server đều có trỏ đến cùng một vùng nhớ

### 3. Lợi ích của Shared Memory

- **Tốc độ cao**: Không cần copy dữ liệu, truy cập trực tiếp vào vùng nhớ
- **Chia sẻ dữ liệu lớn**: Rất hiệu quả cho dữ liệu lớn (hình ảnh, video, v.v.)
- **Đơn giản**: Cấu trúc dữ liệu được ánh xạ trực tiếp
- **Tính linh hoạt**: Có thể sử dụng bất kỳ cấu trúc dữ liệu nào

### 4. Nhược điểm của Shared Memory

- **Không có cơ chế queue tích hợp**: Cần tự quản lý thứ tự các tin nhắn
- **Khó khăn trong debugging**: Dữ liệu bị sửa đổi không rõ từ tiến trình nào
- **Yêu cầu đồng bộ hóa**: Bắt buộc phải sử dụng semaphore/mutex để tránh race condition
- **Quản lý manual**: Phải tự xóa shared memory nếu quên, nó vẫn tồn tại trong hệ thống

---

## Cơ chế Đồng bộ hóa

### Vấn đề Race Condition

Nếu không có cơ chế đồng bộ hóa, các tình huống sau có thể xảy ra:
- Client 1 và Client 2 ghi vào cùng một slot đồng thời → dữ liệu bị hỏng
- Server đang đọc trong khi Client đang ghi → dữ liệu không nhất quán

### Giải pháp: POSIX Named Semaphores

Dự án sử dụng 3 semaphore:

1. **Mutex (`/chat_sem_mutex`)**: Khóa critical section
   - Giá trị ban đầu: 1
   - Server và Client phải gọi `sem_wait()` trước khi đọc/ghi
   - Gọi `sem_post()` sau khi hoàn thành

2. **Full (`/chat_sem_full`)**: Biểu thị số lượng slot có dữ liệu
   - Giá trị ban đầu: 0
   - Server chờ semaphore này để có message
   - Client `post` khi ghi xong

3. **Empty (`/chat_sem_empty`)**: Biểu thị số lượng slot trống
   - Giá trị ban đầu: 10 (vì có 10 slot)
   - Client chờ semaphore này để tìm slot trống
   - Server `post` khi đọc xong

### Luồng đồng bộ hóa

```
Client:
    sem_wait(empty)        # Chờ slot trống
    sem_wait(mutex)        # Khóa
    [Ghi message]
    sem_post(mutex)        # Mở khóa
    sem_post(full)         # Báo có message

Server:
    sem_wait(full)         # Chờ message
    sem_wait(mutex)        # Khóa
    [Đọc message]
    sem_post(mutex)        # Mở khóa
    sem_post(empty)        # Báo slot trống
```

### Code ví dụ

```c
/* Client ghi message */
sem_wait(sem_empty);      /* Chờ slot trống */
sem_wait(sem_mutex);      /* Vào critical section */
/* Tìm slot trống và ghi */
for (i = 0; i < 10; i++) {
    if (shared_mem[i].status == 0) {
        message_init(&shared_mem[i], client_name, message_text);
        break;
    }
}
sem_post(sem_mutex);      /* Rời critical section */
sem_post(sem_full);       /* Báo có message */

/* Server đọc message */
sem_wait(sem_full);       /* Chờ message */
sem_wait(sem_mutex);      /* Vào critical section */
/* Tìm và đọc message */
for (i = 0; i < 10; i++) {
    if (shared_mem[i].status == 1) {
        message_print(&shared_mem[i]);
        shared_mem[i].status = 0;
        break;
    }
}
sem_post(sem_mutex);      /* Rời critical section */
sem_post(sem_empty);      /* Báo slot trống */
```

---

## So sánh với các phương pháp IPC khác

### 1. Pipes (Ống dẫn)

| Tiêu chí | Pipes | Shared Memory |
|----------|-------|---------------|
| **Tốc độ** | Chậm (copy dữ liệu) | Nhanh (truy cập trực tiếp) |
| **Kích thước dữ liệu** | Giới hạn (64KB) | Lớn tùy ý |
| **Hướng truyền** | Một chiều | Hai chiều |
| **Loại tiến trình** | Parent-child hoặc FIFO | Bất kỳ |
| **Đồng bộ hóa** | Tự động (được cung cấp) | Cần semaphore |
| **Độ phức tạp** | Đơn giản | Phức tạp hơn |
| **Vòng đời** | Mất khi tiến trình thoát | Vẫn tồn tại trong kernel |

```c
/* Pipes: Đơn giản nhưng giới hạn */
int pipefd[2];
pipe(pipefd);
write(pipefd[1], "message", strlen("message"));
read(pipefd[0], buffer, sizeof(buffer));
```

### 2. Message Queues (Hàng đợi tin nhắn)

| Tiêu chí | Message Queue | Shared Memory |
|----------|---------------|---------------|
| **Tốc độ** | Trung bình (copy từng message) | Nhanh nhất |
| **Cơ chế queue** | Tích hợp sẵn | Phải tự cài đặt |
| **Định dạng tin** | Có thể có header định dạng | Struct cố định |
| **Ưu tiên** | Có thể đặt priority | Không có |
| **Đồng bộ hóa** | Tự động | Cần semaphore |
| **Dung lượng** | Giới hạn cố định | Tùy ý |
| **Quản lý lỗi** | Dễ (msg nằm trong queue) | Khó (phải xử lý manual) |

```c
/* Message Queue: Có queue tích hợp nhưng chậm */
int qid = msgget(IPC_PRIVATE, IPC_CREAT | 0666);
msgsnd(qid, &msg, sizeof(msg_struct), 0);
msgrcv(qid, &msg, sizeof(msg_struct), 0, 0);
```

### 3. Sockets (TCP/UDP)

| Tiêu chí | Sockets | Shared Memory |
|----------|---------|---------------|
| **Network** | Có (có thể remote) | Không (local chỉ) |
| **Tốc độ** | Chậm (qua network) | Nhanh (local) |
| **Độ phức tạp** | Phức tạp (cần protocol) | Đơn giản (cùng máy) |
| **Độ tin cậy** | TCP đảm bảo | Phụ thuộc vào code |
| **Sử dụng** | Distributed systems | Single machine |

### 4. Bảng tóm tắt

```
┌─────────────────────────────────────────────────────────────┐
│                   So sánh các phương pháp IPC                │
├────────────────┬────────┬──────────┬───────────┬────────────┤
│    Phương      │ Tốc độ │ Kích    │ Đồng bộ  │ Remote    │
│     pháp       │        │ thước   │ tích hợp │           │
├────────────────┼────────┼──────────┼───────────┼────────────┤
│ Pipes          │ ★★★   │ Nhỏ      │ Có        │ Không      │
│ Message Queue  │ ★★    │ Trung    │ Có        │ Không      │
│ Shared Memory  │ ★★★★  │ Lớn      │ Không     │ Không      │
│ Sockets (TCP)  │ ★★    │ Lớn      │ Có        │ Có         │
│ Sockets (UDP)  │ ★★    │ Nhỏ-Trung│ Không     │ Có         │
└────────────────┴────────┴──────────┴───────────┴────────────┘
```

---

## Hướng dẫn sử dụng

### Bước 1: Build dự án

```bash
cd ex2_chatShareMemory
make all       # Build tất cả: server, client, test
```

Hoặc build riêng từng phần:
```bash
make server    # Build server only
make client    # Build client only
make test      # Build test only
```

### Bước 2: Chạy unit tests (tùy chọn)

```bash
make run-test  # Build và chạy unit tests
```

Kết quả mong đợi:
```
========================================
Shared Memory Chat - Unit Tests
========================================

=== Test 1: Message Initialization ===
PASS: Sender name should be 'TestUser'
PASS: Message content should be 'Hello World'
PASS: Status should be 1 (filled)

... (các test khác) ...

========================================
Test Results: 10 passed, 0 failed
========================================
```

### Bước 3: Chạy Server

Mở terminal 1:
```bash
./bin/server
```

Kết quả:
```
[Server] Starting chat server...
[Server] Shared memory and semaphores created successfully.
[Server] Waiting for messages from clients...
[Server] Press Ctrl+C to exit.
```

### Bước 4: Chạy Client (có thể chạy nhiều clients)

Mở terminal 2:
```bash
./bin/client Alice
```

Mở terminal 3 (nếu muốn):
```bash
./bin/client Bob
```

### Bước 5: Gửi tin nhắn

Trong terminal của client, nhập tin nhắn:
```
[Alice] > Hello from Alice
[Alice] > How are you?
```

Server sẽ nhận và in ra:
```
[Message #1] [Alice]: Hello from Alice
[Message #2] [Alice]: How are you?
```

### Bước 6: Dừng ứng dụng

Nhấn **Ctrl+C** trong cửa sổ của server hoặc client để thoát.

Server sẽ tự động dọn dẹp resources:
```
[Server] Shutting down...
[Server] Cleaning up resources...
[Server] Cleanup complete.
```

### Clean up

Xóa các file build:
```bash
make clean
```

---

## Vòng đời Shared Memory

### 1. Tạo (Creation Phase)

```
Server khởi động
    ↓
shm_open() → Tạo shared memory object "/chat_shm"
    ↓
ftruncate() → Cấp phát 2960 bytes
    ↓
mmap() → Ánh xạ vào địa chỉ ảo
    ↓
memset() → Khởi tạo buffer (status = 0)
    ↓
sem_open() → Tạo 3 semaphores
    ↓
Server sẵn sàng chờ message
```

**Lúc này trong kernel:**
- Shared Memory object tồn tại: `/dev/shm/chat_shm` (có thể xem bằng `ls -la /dev/shm/`)
- Semaphores tồn tại: `/dev/shm/sem.chat_sem_mutex`, v.v.
- Reference count = 1 (chỉ server)

### 2. Kết nối (Connection Phase)

```
Client khởi động
    ↓
shm_open() (không O_CREAT) → Mở existing shared memory
    ↓
mmap() → Ánh xạ cùng vùng nhớ
    ↓
sem_open() → Mở existing semaphores
    ↓
Client sẵn sàng ghi message
```

**Lúc này trong kernel:**
- Reference count shared memory = 2 (server + 1 client)
- Có thể có nhiều clients cùng lúc

### 3. Giao tiếp (Communication Phase)

```
Client:                          Server:
sem_wait(empty)  ← Chờ          
sem_wait(mutex)  ← Khóa         
[Ghi message] ←→ [Đọc message]
sem_post(mutex)  ← Mở khóa → sem_wait(mutex) ← Khóa
sem_post(full)   ← Báo có    [Xử lý message]
                              sem_post(mutex)
                              sem_post(empty)
```

### 4. Thoát (Termination Phase)

#### Client thoát:
```
Client nhấn Ctrl+C
    ↓
signal_handler() được gọi
    ↓
munmap() → Hủy ánh xạ
    ↓
shm_close() → Đóng file descriptor
    ↓
sem_close() → Đóng semaphore (không xóa, vẫn tồn tại)
    ↓
Client thoát

→ Shared memory vẫn tồn tại (Reference count = 1)
```

#### Server thoát:
```
Server nhấn Ctrl+C
    ↓
signal_handler() được gọi
    ↓
munmap() → Hủy ánh xạ
    ↓
shm_close() → Đóng file descriptor
    ↓
shm_unlink() → Đánh dấu xóa shared memory
    ↓
sem_close() → Đóng semaphores
    ↓
sem_unlink() → Xóa 3 semaphores
    ↓
Server thoát

→ Shared memory bị xóa hoàn toàn khỏi kernel
→ Nếu có client chưa thoát, client sẽ bị lỗi
```

### 5. Xóa hoàn toàn (Final Cleanup)

**Nếu server quên cleanup (Ctrl+C bị interrupt):**

Shared memory và semaphores vẫn tồn tại trong kernel.

Để xóa manual:
```bash
rm /dev/shm/chat_shm
rm /dev/shm/sem.chat_sem_*
```

Hoặc dùng command:
```bash
ipcrm -M <key>        # Xóa shared memory
ipcrm -S <key>        # Xóa semaphores
```

Hoặc xem danh sách:
```bash
ipcs -m               # Xem shared memory
ipcs -s               # Xem semaphores
```

---

## Lỗi thường gặp và giải pháp

### Lỗi 1: "Cannot open shared memory" (Client không tìm thấy shared memory)

**Nguyên nhân**: Server chưa chạy

**Giải pháp**: Chạy server trước, sau đó mới chạy client

### Lỗi 2: "Connection refused" hoặc "Resource busy"

**Nguyên nhân**: Shared memory/semaphore cũ vẫn tồn tại từ lần chạy trước

**Giải pháp**:
```bash
rm /dev/shm/chat_shm
rm /dev/shm/sem.chat_*
```

### Lỗi 3: Message không xuất hiện trên server

**Nguyên nhân**: Race condition hoặc bug trong đồng bộ hóa

**Giải pháp**: Kiểm tra logic semaphore, bảo đảm không deadlock

---

## Kết luận

Shared Memory là phương pháp IPC nhanh nhất cho các tiến trình trên cùng máy, nhưng đòi hỏi:

1. **Đồng bộ hóa cẩn thận** bằng semaphore/mutex
2. **Quản lý thủ công** vòng đời shared memory
3. **Error handling** chặt chẽ
4. **Cleanup** đúng cách khi thoát

Dự án này minh họa tất cả các yêu cầu này và có thể được mở rộng cho các ứng dụng phức tạp hơn.

---

## Tài liệu tham khảo

- POSIX.1-2008 Shared Memory
- Linux man pages: `man shm_open`, `man mmap`, `man semaphore`
- Advanced Programming in the UNIX Environment (W. Richard Stevens)
