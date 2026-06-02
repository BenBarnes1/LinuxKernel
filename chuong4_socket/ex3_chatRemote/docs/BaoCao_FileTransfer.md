# Báo Cáo: Hệ thống Truyền File qua Socket TCP

**Môn học:** Lập Trình Mạng - Socket TCP/IP  
**Tên dự án:** File Transfer System (Mô hình Nhà - Công ty)  
**Ngôn ngữ:** C (C99 Standard)  
**Nền tảng:** Linux  
**Ngày hoàn thành:** 2026

---

## I. Giới thiệu

Dự án này xây dựng một hệ thống truyền file tin cậy qua mạng TCP/IP, mô phỏng mô hình gửi file giữa nhà (Client) và công ty (Server) qua Internet hoặc mạng nội bộ.

### Đặc điểm chính:
- **Truyền file nhị phân** hỗ trợ các định dạng: ảnh (.jpg, .png), file nén (.zip, .tar), video, v.v.
- **Chia nhỏ file** thành các chunk 4KB tránh tràn bộ nhớ RAM
- **Giao thức bắt tay** (Handshake) đảm bảo tính nhất quán dữ liệu
- **Kiểm chứng dữ liệu** sử dụng checksum XOR
- **Xử lý lỗi toàn diện** cho mạng và file I/O
- **Không có compiler warnings** (-Wall -Wextra -std=c99)

---

## II. Kiến trúc dự án

```
ex3_chatRemote/
├── src/
│   ├── file_utils.h      (Header - định nghĩa giao thức)
│   ├── file_utils.c      (Core logic - đọc/ghi file theo chunk)
│   ├── receiver.c        (Server - nhận file từ client)
│   └── sender.c          (Client - gửi file đến server)
├── tests/
│   └── test_file.c       (Unit test cho file_utils)
├── bin/                  (Thư mục chứa executable sau khi build)
├── docs/
│   └── BaoCao_FileTransfer.md (Báo cáo này)
├── Makefile              (Biên dịch & chạy chương trình)
└── received_files/       (Thư mục chứa file được nhận)
```

---

## III. Giao thức truyền file

### 3.1 Cấu trúc FileHeader

```c
typedef struct {
    uint32_t version;           // Phiên bản giao thức (1)
    char filename[256];         // Tên file (tối đa 255 ký tự)
    off_t file_size;            // Kích thước file (bytes)
    uint32_t checksum;          // Checksum XOR của file
} FileHeader;
```

**Kích thước:** ~268 bytes (sau khi padding)

### 3.2 Quy trình bắt tay (Handshake)

```
[Client]                           [Server]
   |                                   |
   |--- 1. TCP Connect --->            |
   |                          2. Accept|
   |--- 3. Send FileHeader --->        |
   |                          4. Verify|
   |--- 5. Send File Data   --->       |
   |    (theo chunk 4KB)               |
   |--- ... many chunks ... --->       |
   |                          6. Write|
   |                             & Verify
   |--- FIN --->                       |
   |                          7. Close |
```

### 3.3 Chi tiết truyền dữ liệu

**Bước 1: Gửi Header**
- Client gửi `FileHeader` chứa metadata
- Server nhận và validate phiên bản giao thức
- Header được gửi trong một `send()` call

**Bước 2: Truyền File Data**
- File được đọc thành từng block 4096 bytes (CHUNK_SIZE)
- Mỗi chunk gửi ngay bằng `send()`
- Không lưu trữ toàn bộ file trong RAM
- Cho phép truyền file lớn hơn bộ nhớ khả dụng

```c
while ((nread = fread(buffer, 1, CHUNK_SIZE, fp)) > 0) {
    nwritten = send(sockfd, buffer, nread, 0);
    // ... error checking ...
}
```

**Bước 3: Xác minh**
- Tính checksum XOR của file nhận được
- So sánh với checksum gốc
- Báo lỗi nếu không khớp (file bị hỏng trong quá trình truyền)

---

## IV. Tại sao sử dụng chế độ nhị phân ("rb"/"wb")?

### Vấn đề với chế độ text:

Chế độ text (`fopen(..., "r")`) gây ra các vấn đề nghiêm trọng:

| Hệ thống | Vấn đề |
|---------|--------|
| **Unix/Linux** | Chấp nhận CR+LF như LF (ít vấn đề) |
| **Windows** | Chuyển LF → CR+LF khi ghi, CR+LF → LF khi đọc |
| **File nhị phân** | Các byte `0x0A`, `0x0D` bị giải thích sai |

### Ví dụ thực tế:

```
File ảnh gốc: FF D8 FF E0 0A 4A 46 49 46  (JPG header)
                           ↓↓ (LF byte)

Chế độ text Windows:
  → Khi ghi: 0x0A → 0x0D 0x0A  (tăng 1 byte!)
  → File hỏng, không mở được
  → Checksum không khớp → Phát hiện lỗi ✓

Chế độ nhị phân:
  → Giữ nguyên tất cả bytes
  → File truyền chính xác ✓
  → Checksum khớp ✓
```

### Giải pháp:

```c
// ✓ ĐÚNG - Nhị phân
FILE *fp = fopen(filename, "rb");  // Đọc
FILE *fp = fopen(filename, "wb");  // Ghi

// ✗ SAI - Text (gây lỗi)
FILE *fp = fopen(filename, "r");   // Chế độ text
```

---

## V. Chia nhỏ file (Chunking)

### 5.1 Tại sao phải chia nhỏ?

**Giả định:** File 1GB, RAM chỉ có 500MB khả dụng

```c
// ✗ SAI - Load toàn bộ file vào RAM
char *buffer = malloc(1024 * 1024 * 1024);  // 1GB
fread(buffer, 1, 1024*1024*1024, fp);       // OOM!
```

**Giải pháp:** Đọc từng phần nhỏ (4KB)

```c
// ✓ ĐÚNG - Đọc theo chunk
#define CHUNK_SIZE 4096
unsigned char buffer[CHUNK_SIZE];  // 4KB stack

while ((nread = fread(buffer, 1, CHUNK_SIZE, fp)) > 0) {
    send(sockfd, buffer, nread, 0);
    // buffer được tái sử dụng cho chunk tiếp theo
}
```

### 5.2 Lý do chọn 4096 bytes?

- **4KB = Kích thước page memory** trên hầu hết Linux kernel
- **Phù hợp với TCP MSS** (Maximum Segment Size)
- **Hiệu suất I/O tối ưu** với file system (ext4, btrfs, v.v.)
- **Đủ lớn** để giảm overhead, **đủ nhỏ** để vừa stack/cache

### 5.3 Luồng xử lý

```
Sender (file_utils.c):
  1. fopen(file, "rb")
  2. while fread(4KB)
       send(socket, 4KB)
  3. fclose()

Receiver (file_utils.c):
  1. fopen(output, "wb")
  2. while recv(socket, 4KB)
       fwrite(4KB, output)
  3. fclose()
```

Mỗi chunk độc lập → Không phụ thuộc kích thước RAM

---

## VI. Quản lý lỗi và bảo mật

### 6.1 SO_REUSEADDR

**Vấn đề:** Server vừa đóng, kết nối cũ vẫn trong trạng thái TIME_WAIT (30-120 giây)

```
$ ./receiver &
... (chạy 1 phút)
$ pkill receiver
$ ./receiver
Error: Address already in use
```

**Giải pháp:**

```c
int reuse_addr_flag = 1;
setsockopt(server_sock, SOL_SOCKET, SO_REUSEADDR,
           &reuse_addr_flag, sizeof(reuse_addr_flag));
```

Cho phép tái sử dụng port ngay lập tức.

### 6.2 Xử lý lỗi mạng

```c
// recv() có thể trả về:
ssize_t nread = recv(sockfd, buffer, len, 0);

if (nread == -1) {
    // Lỗi socket (EAGAIN, ECONNRESET, v.v.)
    perror("recv");
}

if (nread == 0) {
    // Peer closed connection gracefully
    // Nếu chưa nhận đủ dữ liệu → LỖI
    fprintf(stderr, "Connection closed prematurely\n");
}
```

### 6.3 Kiểm tra giá trị trả về

Mỗi hàm I/O phải kiểm tra trả về:

| Hàm | Trả về thành công | Trả về lỗi |
|-----|-------------------|-----------|
| `fopen()` | File pointer | NULL |
| `fread()` | Bytes đọc | < mong muốn hoặc ferror() |
| `send()` | Bytes sent | -1 |
| `recv()` | Bytes received | -1 hoặc 0 |
| `socket()` | File descriptor | -1 |
| `bind()` | 0 | -1 |
| `close()` | 0 | -1 |

### 6.4 Giải phóng tài nguyên

```c
// ✓ Đúng - Đóng file và socket
FILE *fp = fopen(..., "rb");
if (fp == NULL) { /* error */ return -1; }

int sock = socket(...);
if (sock == -1) { fclose(fp); return -1; }

/* ... use fp and sock ... */

fclose(fp);      // Phải đóng file
close(sock);     // Phải đóng socket
```

---

## VII. Compiler Warnings

### 7.1 Cách biên dịch không có cảnh báo

```bash
gcc -Wall -Wextra -std=c99 -g -O2 -c src/file_utils.c
```

**Giải thích cờ:**
- `-Wall` : Enable most common warnings
- `-Wextra` : Enable additional warnings
- `-std=c99` : Sử dụng C99 standard (có `off_t`, `uint32_t`, v.v.)
- `-g` : Include debug symbols (để dùng gdb)
- `-O2` : Optimization level 2

### 7.2 Xử lý unused parameter

```c
// ✗ SAI - Compiler cảnh báo unused parameter 'sig'
void handle_signal(int sig) {
    printf("Shutting down...\n");
}

// ✓ ĐÚNG - Dùng (void) cast
void handle_signal(int sig) {
    (void)sig;  // Suppress warning
    printf("Shutting down...\n");
}
```

### 7.3 Dùng `inet_pton()` thay `inet_aton()`

```c
// ✗ SAI - inet_aton bị deprecated
struct in_addr addr;
inet_aton("192.168.1.100", &addr);

// ✓ ĐÚNG - inet_pton có return value rõ ràng
struct in_addr addr;
if (inet_pton(AF_INET, "192.168.1.100", &addr) != 1) {
    fprintf(stderr, "Invalid IP\n");
    return -1;
}
```

### 7.4 Kiểu dữ liệu cho file size

```c
// ✗ SAI - int tràn số ở ~2.1GB
int file_size = 3 * 1024 * 1024 * 1024;  // 3GB → INTEGER OVERFLOW

// ✓ ĐÚNG - off_t hỗ trợ file lớn
off_t file_size = get_file_size("large_file.bin");
```

---

## VIII. NAT và Port Forwarding

### 8.1 Sơ đồ mạng

```
[Nhà - Client]                     [ISP Router]              [Công ty]
    |                                  |                        |
  192.168.1.100:random          Công IP: 203.0.113.50       203.0.113.100:9999
    |                                  |                        |
    +---------- Internet -----+--------+
                              |
    NAT Translate:
    203.0.113.50:random → 203.0.113.100:9999
```

### 8.2 Thiết lập Port Forwarding

**Trên Router nhà (tìm giao diện quản lý):**

1. Truy cập: `http://192.168.1.1` (hoặc địa chỉ IP router)
2. Đăng nhập admin
3. Tìm mục "Port Forwarding"
4. Tạo rule:
   ```
   External Port: 9999
   Internal IP: 192.168.1.100
   Internal Port: 9999
   Protocol: TCP
   ```

### 8.3 Cách chạy thử nghiệm

**Tại nhà:**
```bash
# Terminal 1: Chạy receiver
./bin/receiver 9999

# Kiểm tra public IP
curl ifconfig.io  # Giả sử: 203.0.113.50
```

**Tại công ty (hoặc máy khác):**
```bash
# Terminal 2: Gửi file qua Internet
./bin/sender /path/to/file.bin 203.0.113.50 9999
```

### 8.4 Xác định Public IP

```bash
# Cách 1: Sử dụng curl
curl ifconfig.io

# Cách 2: Sử dụng wget
wget -qO- https://checkip.amazonaws.com

# Cách 3: Trên router
# Đăng nhập giao diện quản lý router → Xem status

# Cách 4: SSH từ máy khác
ssh user@home_public_ip
```

---

## IX. Hướng dẫn sử dụng

### 9.1 Biên dịch

```bash
cd ex3_chatRemote/
make              # Biên dịch sender + receiver
make test         # Biên dịch và chạy unit test
make clean        # Xóa build artifacts
```

### 9.2 Chạy hệ thống

**Terminal 1 (Receiver - Server):**
```bash
./bin/receiver 9999
```

**Terminal 2 (Sender - Client):**
```bash
./bin/sender /path/to/file.bin 127.0.0.1 9999
```

### 9.3 Truyền file lớn

```bash
# Tạo file 100MB để test
dd if=/dev/urandom of=large_file.bin bs=1M count=100

# Terminal 1: Chạy receiver
./bin/receiver

# Terminal 2: Gửi
./bin/sender large_file.bin 127.0.0.1 9999

# Terminal 1 output:
# Header received: filename='large_file.bin', size=104857600 bytes
#   Received 40960 bytes...
#   Received 81920 bytes...
# File reception complete: 104857600 bytes received
# ✓ Checksum verification PASSED (0x3a7b2c1d)
```

### 9.4 Unit Test

```bash
make test

# Output:
# [PASS] Create test file
# [PASS] get_file_size returns correct size
# [PASS] get_file_size returns -1 for non-existent file
# ...
# Test Results Summary
# ========================================
# Passed: 42
# Failed: 0
# Total:  42
# SUCCESS: All tests passed
```

---

## X. Các tính năng nâng cao

### 10.1 Mở rộng khả năng

1. **Multi-client receiver** - Sử dụng pthread
   ```c
   pthread_t thread_id;
   pthread_create(&thread_id, NULL, handle_client_thread, 
                  (void *)(intptr_t)client_sock);
   ```

2. **Compression** - Nén file trước khi gửi
   ```c
   // Sử dụng zlib để nén
   gzip input_file output_file.gz
   ./sender output_file.gz server_ip
   ```

3. **Resume capability** - Tiếp tục truyền file từ vị trí dừng
   ```c
   // Thêm offset vào FileHeader
   // Server check: if (file_exists) start from EOF
   ```

4. **Encryption** - Mã hóa AES-256
   ```c
   // Sử dụng OpenSSL libcrypto
   EVP_encrypt_init_ex(...);
   EVP_EncryptUpdate(...);
   ```

### 10.2 Monitoring và logging

```c
// Ghi log vào file
FILE *logfile = fopen("transfer.log", "a");
fprintf(logfile, "[%s] File: %s, Size: %ld, Checksum: 0x%x\n",
        timestamp, filename, filesize, checksum);
fclose(logfile);
```

---

## XI. Kết luận

Dự án này minh họa:

✓ **Giao thức tin cậy** truyền file qua TCP/IP  
✓ **Quản lý bộ nhớ hiệu quả** với chunking  
✓ **Xử lý lỗi toàn diện** cho mạng và I/O  
✓ **Code chất lượng cao** không có compiler warnings  
✓ **Hỗ trợ file nhị phân** mọi định dạng  
✓ **Khả năng mở rộng** cho các tính năng nâng cao  

---

## XII. Tài liệu tham khảo

- **POSIX Socket API:** `man socket`, `man send`, `man recv`
- **File I/O:** `man fopen`, `man fread`, `man fwrite`
- **TCP/IP:** RFC 793 (TCP), RFC 791 (IP)
- **Network Programming:** "Unix Network Programming" - Stevens & Rago
- **Linux:** `man inet_pton`, `man setsockopt`, `man stat`

---

*Hoàn thành: 2026 | Lập trình viên: Student*
