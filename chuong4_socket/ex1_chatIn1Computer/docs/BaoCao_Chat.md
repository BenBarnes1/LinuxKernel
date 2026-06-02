# Báo Cáo: Ứng Dụng Chat TCP 1-1 Trên Linux

## 1. Tổng Quan

Đây là một ứng dụng Chat dạng 1-1 (Client-Server) sử dụng Socket TCP trên Linux. Ứng dụng hỗ trợ giao tiếp hai chiều (Full-duplex) giữa Server và Client thông qua lập trình đa luồng (Multi-threading).

### Thông số kỹ thuật:
- **Địa chỉ Server**: 127.0.0.1 (localhost)
- **Cổng**: 8080
- **Giao thức**: TCP (SOCK_STREAM)
- **Mô hình**: Multi-threaded Full-duplex Chat
- **Ngôn ngữ**: C99
- **Công cụ kiểm thử**: Valgrind (Memcheck + Helgrind)

## 2. Kiến Trúc Dự Án

```
ex1_chatIn1Computer/
├── src/
│   ├── chat_utils.h      # Header file chứa định nghĩa hàm tiện ích
│   ├── chat_utils.c      # Triển khai các hàm tiện ích
│   ├── server.c          # Mã nguồn chính của Server
│   └── client.c          # Mã nguồn chính của Client
├── tests/
│   └── test_chat.c       # Unit tests cho các hàm trong chat_utils.c
├── bin/                  # Thư mục chứa file thực thi
│   ├── server
│   ├── client
│   └── test_chat
├── docs/
│   └── BaoCao_Chat.md    # Báo cáo này
└── Makefile              # Build system
```

## 3. Vòng Đời Kết Nối TCP

### 3.1 Phía Server

```
1. socket()    → Tạo socket
2. bind()      → Gắn socket với địa chỉ/cổng
3. listen()    → Chuyển socket thành passive socket
4. accept()    → Chờ kết nối từ client
5. send/recv   → Trao đổi dữ liệu
6. close()     → Đóng kết nối
```

### 3.2 Phía Client

```
1. socket()    → Tạo socket
2. connect()   → Kết nối đến server
3. send/recv   → Trao đổi dữ liệu
4. close()     → Đóng kết nối
```

### 3.3 Chi tiết từng bước:

#### **socket()**
```c
int socket(int domain, int type, int protocol);
```
- Tạo một socket mới
- `AF_INET`: Sử dụng IPv4
- `SOCK_STREAM`: TCP (đảm bảo truyền tuần tự, không mất dữ liệu)

#### **bind() - Gắn socket vào địa chỉ/cổng**
```c
int bind(int sockfd, const struct sockaddr *addr, socklen_t addrlen);
```
- Chỉ cần sử dụng trên Server
- Gắn socket với một địa chỉ IP và cổng cụ thể
- Nếu cổng vừa bị dùng, sẽ nhận lỗi "Address already in use"

#### **listen() - Chuyển thành passive socket**
```c
int listen(int sockfd, int backlog);
```
- Chỉ cần sử dụng trên Server
- Chuẩn bị socket để chỉ nhận các yêu cầu kết nối
- `backlog`: Số lượng kết nối chờ tối đa

#### **accept() - Chấp nhận kết nối từ client**
```c
int accept(int sockfd, struct sockaddr *addr, socklen_t *addrlen);
```
- Server chờ ở đây cho đến khi có client kết nối
- Trả về một socket descriptor mới để giao tiếp với client
- Thông tin client được trả về trong `addr`

#### **connect() - Client kết nối đến server**
```c
int connect(int sockfd, const struct sockaddr *addr, socklen_t addrlen);
```
- Client sử dụng để kết nối đến server
- Phải chỉ định địa chỉ IP và cổng của server

#### **send() / recv() - Trao đổi dữ liệu**
```c
ssize_t send(int sockfd, const void *buf, size_t len, int flags);
ssize_t recv(int sockfd, void *buf, size_t len, int flags);
```
- Gửi/nhận dữ liệu qua socket
- Trả về số byte thực tế được gửi/nhận

#### **close() - Đóng kết nối**
```c
int close(int fd);
```
- Đóng socket descriptor
- Giải phóng các tài nguyên liên kết

## 4. SO_REUSEADDR: Tại Sao Cần Thiết?

### 4.1 Vấn đề "Address already in use"

Khi một server bị dừng, socket của nó chuyển sang trạng thái `TIME_WAIT` kéo dài 60-120 giây. Nếu thử khởi động lại server ngay, hệ điều hành sẽ từ chối vì cổng vẫn đang trong trạng thái `TIME_WAIT`.

```
Error: bind failed: Address already in use
```

### 4.2 Giải pháp: SO_REUSEADDR

```c
int opt = 1;
if (setsockopt(server_socket, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt)) < 0) {
    perror("setsockopt SO_REUSEADDR failed");
    exit(EXIT_FAILURE);
}
```

**Tác dụng**:
- Cho phép socket ràng buộc lại với địa chỉ/cổng mà vừa mới được giải phóng
- Phải gọi **TRƯỚC** `bind()`

**Lưu ý**:
- Chỉ cần sử dụng trên Server
- Không làm giảm bảo mật vì chỉ cho phép kết nối từ cùng máy

### 4.3 Cấp độ Socket Options

- `SOL_SOCKET`: Mức độ socket (tất cả các socket đều có)
- Các mức độ khác: `IPPROTO_TCP`, `IPPROTO_UDP`, v.v.

## 5. Tại Sao Phải Dùng fgets() Thay Vì gets()?

### 5.1 Vấn đề với gets()

```c
char buffer[100];
gets(buffer);  // KHÔNG AN TOÀN!!!
```

**Rủi ro Buffer Overflow**:
- `gets()` không kiểm tra độ dài nhập vào
- Nếu người dùng nhập nhiều hơn 100 ký tự, nó sẽ ghi đè lên bộ nhớ bên ngoài buffer
- Lỗi này có thể dẫn đến crash hoặc là lỗ hổng bảo mật

**Ví dụ lỗi**:
```
Input: aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa (>100 ký tự)
→ Crash: Segmentation fault
```

### 5.2 Giải pháp: Sử dụng fgets()

```c
char buffer[100];
fgets(buffer, sizeof(buffer), stdin);  // AN TOÀN
```

**Ưu điểm**:
- Kiểm tra độ dài tối đa: `sizeof(buffer) - 1` ký tự
- Bảo vệ khỏi buffer overflow
- Tự động đọc ký tự newline (`\n`) vào buffer

**Sử dụng trong dự án**:
```c
if (fgets(buffer, MAX_BUFFER_SIZE, stdin) == NULL) {
    perror("fgets failed");
    exit(EXIT_FAILURE);
}

// Xóa ký tự newline nếu có
remove_newline(buffer);

// Kiểm tra độ dài tin nhắn
if (validate_message(buffer) != 1) {
    printf("Error: Invalid message\n");
    continue;
}
```

### 5.3 Lưu ý về hàm gets()

- **Đã bị loại bỏ từ C11 standard**
- Không nên sử dụng trong bất kỳ tình huống nào
- Thay vào đó: `fgets()`, `scanf("%99s", buffer)` (với limit kích thước)

## 6. Đa Luồng (Multi-threading) & Full-duplex

### 6.1 Cấu trúc Luồng trong Server/Client

Cả Server và Client đều sử dụng 2 luồng:

1. **Luồng nhận (recv_thread)**
   - Liên tục lắng nghe tin nhắn từ phía đối tác
   - Khi nhận được tin nhắn, hiển thị nó lên màn hình
   - Khi phía đối tác gửi "exit", đóng kết nối an toàn

2. **Luồng gửi (send_thread)**
   - Chờ người dùng nhập tin nhắn từ bàn phím
   - Kiểm tra độ dài tin nhắn
   - Gửi tin nhắn sang phía đối tác

### 6.2 Tạo Luồng

```c
pthread_t recv_thread, send_thread;

if (pthread_create(&recv_thread, NULL, receive_messages, NULL) != 0) {
    perror("pthread_create failed");
    exit(EXIT_FAILURE);
}

if (pthread_create(&send_thread, NULL, send_messages, NULL) != 0) {
    perror("pthread_create failed");
    exit(EXIT_FAILURE);
}
```

**Tham số**:
- `&recv_thread`: Con trỏ lưu ID của luồng
- `NULL`: Sử dụng thuộc tính mặc định
- `receive_messages`: Hàm chạy trong luồng
- `NULL`: Không có đối số cho hàm

### 6.3 Chờ Luồng Hoàn Thành

```c
// Chờ cả 2 luồng kết thúc
pthread_join(recv_thread, NULL);
pthread_join(send_thread, NULL);
```

**Tác dụng**:
- Đảm bảo chương trình không kết thúc sớm
- Tránh memory leak từ luồng
- Dòng code chính bị chặn cho đến khi luồng kết thúc

### 6.4 Đồng Bộ Hóa: Mutex

```c
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

// Bảo vệ biến toàn cục `should_exit`
pthread_mutex_lock(&mutex);
should_exit = 1;
pthread_mutex_unlock(&mutex);

// Xóa mutex khi không dùng
pthread_mutex_destroy(&mutex);
```

**Tác dụng**:
- Ngăn chặn race condition (multiple threads truy cập cùng lúc)
- Đảm bảo nhất quán dữ liệu

## 7. Các Hàm Tiện Ích (chat_utils.c)

### 7.1 remove_newline()
```c
int remove_newline(char *str);
```
- Xóa ký tự `\n` ở cuối chuỗi
- Trả về 0 nếu thành công, -1 nếu NULL

### 7.2 validate_message()
```c
int validate_message(const char *message);
```
- Kiểm tra tin nhắn có hợp lệ không
- Trả về:
  - `1`: Hợp lệ
  - `0`: Rỗng hoặc chỉ chứa khoảng trắng
  - `-1`: Quá dài hoặc NULL

### 7.3 is_exit_command()
```c
int is_exit_command(const char *message);
```
- Kiểm tra tin nhắn có phải lệnh "exit" không
- So sánh không phân biệt chữ hoa/chữ thường (case-insensitive)
- Trả về 1 nếu đúng, 0 nếu sai

### 7.4 trim_whitespace()
```c
char* trim_whitespace(char *str);
```
- Xóa khoảng trắng ở đầu và cuối chuỗi
- Trả về con trỏ đến chuỗi đã cắt

## 8. Kiểm Thử (Unit Tests)

### 8.1 Cấu Trúc Unit Tests

File `tests/test_chat.c` chứa các bài kiểm thử cho tất cả hàm trong `chat_utils.c`.

Các test được tổ chức thành nhóm:
1. **test_remove_newline()**: Kiểm thử xóa ký tự xuống dòng
2. **test_validate_message()**: Kiểm thử xác thực tin nhắn
3. **test_is_exit_command()**: Kiểm thử lệnh exit
4. **test_trim_whitespace()**: Kiểm thử cắt khoảng trắng
5. **test_message_workflow()**: Kiểm thử luồng công việc tích hợp

### 8.2 Chạy Unit Tests

**Biên dịch và chạy**:
```bash
make test
```

**Kết quả mong đợi**:
```
=====================================
   Chat Utils Unit Test Suite
=====================================

--- Testing remove_newline() ---
[PASS] remove_newline: string with newline
[PASS] remove_newline: string without newline
...

=====================================
Test Results: 25 PASSED, 0 FAILED
=====================================
```

### 8.3 Định Nghĩa Macro TEST_ASSERT

```c
#define TEST_ASSERT(condition, test_name) \
    do { \
        if (condition) { \
            printf("[PASS] %s\n", test_name); \
            tests_passed++; \
        } else { \
            printf("[FAIL] %s\n", test_name); \
            tests_failed++; \
        } \
    } while(0)
```

## 9. Kiểm Tra Rò Rỉ Bộ Nhớ & Xung Đột Luồng

### 9.1 Valgrind: Công Cụ Kiểm Thử

Valgrind là một công cụ mạnh mẽ để phát hiện:
- **Rò rỉ bộ nhớ** (Memory leaks)
- **Tràn bộ đệm** (Buffer overflow)
- **Xung đột luồng** (Thread race conditions)
- **Sử dụng bộ nhớ sau khi giải phóng** (Use-after-free)

### 9.2 Cài Đặt Valgrind

```bash
# Trên Ubuntu/Debian
sudo apt-get install valgrind

# Trên Fedora/RHEL
sudo dnf install valgrind
```

### 9.3 Memcheck: Kiểm Tra Bộ Nhớ

```bash
make memcheck
```

Hoặc chạy trực tiếp:
```bash
valgrind --leak-check=full --show-leak-kinds=all --track-origins=yes --verbose bin/test_chat
```

**Các tùy chọn**:
- `--leak-check=full`: Kiểm tra chi tiết mọi rò rỉ
- `--show-leak-kinds=all`: Hiển thị tất cả loại rò rỉ
- `--track-origins=yes`: Theo dõi nguồn gốc bộ nhớ chưa khởi tạo
- `--verbose`: Chế độ chi tiết

**Ví dụ đầu ra**:
```
==12345== HEAP SUMMARY:
==12345==     in use at exit: 0 bytes in 0 blocks
==12345==   total heap alloc: 0 bytes in 0 blocks
==12345==   total heap freed: 0 bytes in 0 blocks
==12345==   total reloc: 0 bytes in 0 blocks
==12345== 
==12345== All heap blocks were freed -- no leaks are possible
```

### 9.4 Helgrind: Kiểm Tra Xung Đột Luồng

```bash
make helgrind
```

Hoặc chạy trực tiếp:
```bash
valgrind --tool=helgrind --verbose bin/test_chat
```

**Tác dụng**:
- Phát hiện data races (nhiều luồng truy cập cùng biến không đồng bộ)
- Phát hiện deadlock (các luồng chờ lẫn nhau vô hạn)
- Kiểm tra sử dụng mutex đúng cách

**Ví dụ cảnh báo**:
```
==12345== Possible data race during read of size 4 at 0x... by thread #2
```

### 9.5 Chạy Cả Hai Kiểm Tra

```bash
make check
```

Lệnh này sẽ chạy cả Memcheck và Helgrind.

## 10. Hướng Dẫn Sử Dụng

### 10.1 Biên Dịch Dự Án

```bash
# Biên dịch tất cả
make

# Biên dịch lại từ đầu
make rebuild

# Xem các tùy chọn
make help
```

### 10.2 Chạy Unit Tests

```bash
make test
```

### 10.3 Kiểm Tra Bộ Nhớ

```bash
make memcheck    # Chỉ memcheck
make helgrind    # Chỉ helgrind
make check       # Cả hai
```

### 10.4 Chạy Chat Application

**Terminal 1 - Khởi động Server**:
```bash
make server
# hoặc
./bin/server
```

**Terminal 2 - Khởi động Client**:
```bash
make client
# hoặc
./bin/client
```

**Ví dụ giao tiếp**:
```
# Server Terminal
=== Chat Server Started ===
Waiting for messages. Type 'exit' to quit.
Client connected from 127.0.0.1:54321

> Hi from server
> How are you?
> exit

# Client Terminal
=== Chat Client Started ===
Connected to server!
> Hi from client
> I'm doing great!
> exit
```

### 10.5 Dọn Dẹp

```bash
make clean
```

## 11. Xử Lý Lỗi

### 11.1 Lỗi "Address already in use"

**Nguyên nhân**: Cổng vừa bị sử dụng chưa được giải phóng hoàn toàn

**Giải pháp**:
1. Chạy `make clean` và biên dịch lại
2. Hoặc dùng SO_REUSEADDR (đã được cài đặt trong mã)

### 11.2 Lỗi "Connection refused"

**Nguyên nhân**: Server chưa khởi động khi client kết nối

**Giải pháp**:
1. Đảm bảo server đang chạy
2. Kiểm tra địa chỉ IP và cổng có đúng không

### 11.3 Lỗi "Broken pipe"

**Nguyên nhân**: Phía đối tác đã đóng kết nối bất ngờ

**Giải pháp**: Mã đã xử lý lỗi này bằng cách kiểm tra giá trị trả về của `send()`

## 12. Tính Năng Bảo Mật

1. ✅ Sử dụng `fgets()` thay vì `gets()` → Chống buffer overflow
2. ✅ Kiểm tra độ dài tin nhắn → Chống DoS bằng tin nhắn quá dài
3. ✅ Kiểm tra lỗi cho tất cả syscall → Xử lý tình huống bất thường
4. ✅ SO_REUSEADDR → Tránh kẹt cổng
5. ✅ pthread_join() → Tránh rò rỉ bộ nhớ luồng
6. ✅ Mutex → Ngăn data race

## 13. Định Hướng Phát Triển

### Tính Năng Có Thể Thêm:
- [ ] Hỗ trợ nhiều client cùng lúc (Cần thêm logic quản lý client)
- [ ] Mã hóa tin nhắn (SSL/TLS)
- [ ] Lưu lịch sử chat vào file
- [ ] User authentication
- [ ] Message timestamps
- [ ] Emoji/Unicode support

## 14. Tài Liệu Tham Khảo

### Trang Man (Manual)
```bash
man socket
man bind
man listen
man accept
man connect
man send
man recv
man pthread_create
man pthread_join
man valgrind
man helgrind
```

### Link Tham Khảo
- [Linux Socket Programming](https://www.man7.org/linux/man-pages/man7/socket.7.html)
- [Valgrind Documentation](https://valgrind.org/docs/manual/)
- [POSIX Threads](https://man7.org/linux/man-pages/man7/pthreads.7.html)

---

**Ngày soạn**: May 24, 2026  
**Phiên bản**: 1.0  
**Trạng thái**: Hoàn thành
