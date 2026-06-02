# Báo Cáo: Chương Trình Chat 1-1 Qua Mạng LAN với Socket TCP

## Mục Lục
1. [Giới thiệu](#giới-thiệu)
2. [Kiến trúc dự án](#kiến-trúc-dự-án)
3. [Nguyên lý INADDR_ANY](#nguyên-lý-inaddr_any)
4. [Cách lấy IP LAN](#cách-lấy-ip-lan)
5. [Hướng dẫn sử dụng](#hướng-dẫn-sử-dụng)
6. [Yêu cầu bảo mật và chuẩn hóa code](#yêu-cầu-bảo-mật-và-chuẩn-hóa-code)

---

## Giới thiệu

Đây là chương trình Chat 1-1 (một-một) theo mô hình **Client-Server** sử dụng **Socket TCP** để giao tiếp qua mạng LAN. 

**Đặc điểm chính:**
- Server lắng nghe trên tất cả các giao diện mạng (INADDR_ANY)
- Client kết nối bằng cách nhập IP của Server qua dòng lệnh
- Giao tiếp **full-duplex** (vừa gửi vừa nhận) bằng **pthread**
- Hỗ trợ chat thời gian thực với định dạng rõ ràng
- Kiểm tra bộ đệm an toàn, không tràn bộ nhớ
- Mã tuân theo chuẩn **C99** với các warning được xử lý triệt để

---

## Kiến trúc Dự Án

```
ex2_chatInLAN/
├── src/
│   ├── chat_utils.h          # Header của các hàm tiện ích
│   ├── chat_utils.c          # Implement các hàm tiện ích
│   ├── server.c              # Chương trình Server
│   └── client.c              # Chương trình Client
├── tests/
│   └── test_chat.c           # Unit Test
├── bin/                       # Thư mục chứa các tệp thực thi
├── docs/
│   └── BaoCao_LAN.md         # Báo cáo này
├── Makefile                  # Makefile để biên dịch
└── README.md                 # Hướng dẫn

```

**Các hàm tiện ích trong chat_utils:**
- `create_server_socket(port)` - Tạo socket Server với INADDR_ANY
- `create_client_socket(ip, port)` - Tạo socket Client và kết nối
- `accept_client_connection(server_socket)` - Chấp nhận kết nối từ Client
- `trim_newline(str)` - Loại bỏ ký tự newline
- `is_valid_ip(ip)` - Kiểm tra IP hợp lệ
- `cleanup_socket(fd)` - Đóng và dọn dẹp socket an toàn
- `print_info()`, `print_error()`, `print_message()` - In output có màu

---

## Nguyên lý INADDR_ANY

### INADDR_ANY là gì?

`INADDR_ANY` là một hằng số trong lập trình socket TCP/IP, được sử dụng để thay thế cho một địa chỉ IP cụ thể. Trong code:

```c
struct sockaddr_in server_addr;
memset(&server_addr, 0, sizeof(server_addr));
server_addr.sin_family = AF_INET;
server_addr.sin_addr.s_addr = htonl(INADDR_ANY);  /* Tất cả IP (0.0.0.0) */
server_addr.sin_port = htons(PORT);
```

Giá trị `INADDR_ANY` tương đương với `0.0.0.0` - có nghĩa là:

| Giá trị | Ý nghĩa |
|--------|---------|
| **INADDR_ANY** | Lắng nghe trên **TẤT CẢ** giao diện mạng của máy |
| **127.0.0.1** | Chỉ lắng nghe trên loopback (localhost) |
| **192.168.1.100** | Lắng nghe riêng trên một giao diện cụ thể |

### Lợi ích của INADDR_ANY

1. **Tính linh hoạt**: Server có thể nhận kết nối từ bất kỳ Client nào trong LAN
2. **Không cần hardcode IP**: Server không cần biết IP của mình
3. **Hỗ trợ đa giao diện**: Nếu máy có nhiều card mạng, cùng một cổng có thể nhận từ tất cả

### Ví dụ minh họa

```c
/* ❌ KHÔNG TỐT: Hardcode IP */
server_addr.sin_addr.s_addr = inet_addr("192.168.1.100");

/* ✅ TỐT: Dùng INADDR_ANY */
server_addr.sin_addr.s_addr = htonl(INADDR_ANY);
```

Với `INADDR_ANY`, máy chủ có thể:
- Nhận kết nối từ `192.168.1.50` ✓
- Nhận kết nối từ `192.168.1.100` ✓
- Nhận kết nối từ `192.168.2.10` ✓
- Nhận kết nối từ `10.0.0.5` ✓

---

## Cách Lấy IP LAN

Để kết nối Client tới Server, cần biết IP của Server. Dưới đây là các cách lấy IP LAN:

### 1. Sử dụng lệnh `ip a`

```bash
$ ip a
```

**Output mẫu:**
```
1: lo: <LOOPBACK,UP,LOWER_UP> mtu 65536 qdisc noqueue state UNKNOWN
    link/loopback 00:00:00:00:00:00 brd 00:00:00:00:00:00
    inet 127.0.0.1/8 scope host lo

2: eth0: <BROADCAST,MULTICAST,UP,LOWER_UP> mtu 1500 qdisc fq_codel state UP qlen 1000
    link/ether 08:00:27:f1:2a:3c brd ff:ff:ff:ff:ff:ff
    inet 192.168.1.100/24 brd 192.168.1.255 scope global eth0

3: wlan0: <BROADCAST,MULTICAST,UP,LOWER_UP> mtu 1500 qdisc noqueue state UP qlen 1000
    link/ether 52:54:00:12:34:56 brd ff:ff:ff:ff:ff:ff
    inet 192.168.56.10/24 scope global wlan0
```

**Giải thích:**
- `eth0` có IP: **192.168.1.100**
- `wlan0` có IP: **192.168.56.10**
- `lo` là loopback (127.0.0.1) - chỉ dùng cho localhost

### 2. Sử dụng lệnh `ifconfig`

```bash
$ ifconfig
```

**Output mẫu:**
```
eth0: flags=4163<UP,BROADCAST,RUNNING,MULTICAST>  mtu 1500
        inet 192.168.1.100  netmask 255.255.255.0  broadcast 192.168.1.255
        inet6 fe80::a00:27ff:fe4e:66a1  prefixlen 64  scopeid 0x20<link>
        ether 08:00:27:f1:2a:3c  txqueuelen 1000

wlan0: flags=4163<UP,BROADCAST,RUNNING,MULTICAST>  mtu 1500
        inet 192.168.56.10  netmask 255.255.255.0  broadcast 192.168.56.255
```

### 3. Sử dụng lệnh `hostname -I`

```bash
$ hostname -I
192.168.1.100 192.168.56.10
```

### 4. Sử dụng lệnh `getent`

```bash
$ getent hosts $(hostname)
192.168.1.100  mycomputer
```

---

## Hướng dẫn Sử dụng

### Chuẩn bị

1. **Biên dịch chương trình:**
   ```bash
   $ make all
   ```
   
   Hoặc chỉ biên dịch một phần:
   ```bash
   $ make          # Tất cả
   $ make clean    # Xóa file cũ
   $ make test     # Chạy test
   ```

2. **Xác định IP của Server:**
   ```bash
   $ ip a          # Lấy IP LAN của Server
   ```
   
   Giả sử Server có IP: `192.168.1.100`

### Chạy chương trình

#### **Terminal 1 (Server):**
```bash
$ cd ex2_chatInLAN
$ ./bin/server

[INFO] === Chat Server (LAN Mode) ===
[INFO] Server listening on 0.0.0.0:8080 (INADDR_ANY)
[INFO] Waiting for client connection...
```

Server sẽ chờ Client kết nối.

#### **Terminal 2 (Client - máy khác trong LAN):**
```bash
$ cd ex2_chatInLAN
$ ./bin/client 192.168.1.100

[INFO] === Chat Client (LAN Mode) ===
[INFO] Connecting to server at 192.168.1.100:8080...
[INFO] Connected to server at 192.168.1.100:8080
[INFO] Starting bidirectional communication...
[INFO] Type 'exit' to disconnect
```

### Giao tiếp

```
[SERVER] Hello Client!
<CLIENT> Hello Server!
[CLIENT] How are you?
<SERVER> I'm fine, thanks!
[SERVER] exit
[INFO] Server requesting disconnection
```

Gõ `exit` để ngắt kết nối.

---

## Yêu cầu Bảo mật & Chuẩn hóa Code

### 1. Xử lý Compiler Warnings

#### **strcasecmp**
- **Vấn đề**: Nếu không include `<strings.h>`, gặp lỗi chuẩn C99
- **Giải pháp**: Dùng flag `-D_POSIX_C_SOURCE=200809L` trong Makefile

#### **Unused Parameter**
- **Vấn đề**: Các hàm thread có tham số `arg` nhưng không dùng
- **Giải pháp**: Thêm `(void)arg;` ở đầu hàm
```c
void *receive_messages(void *arg) {
    (void)arg;  /* Suppress unused parameter warning */
    // ...
}
```

#### **inet_aton → inet_pton**
- **Vấn đề**: `inet_aton()` không chuẩn, không an toàn
- **Giải pháp**: Dùng `inet_pton(AF_INET, ...)`
```c
/* ❌ Cũ (không tốt) */
inet_aton(server_ip, &server_addr.sin_addr);

/* ✅ Mới (tốt) */
inet_pton(AF_INET, server_ip, &server_addr.sin_addr);
```

#### **Buffer Overflow Prevention**
- **Vấn đề**: Khi memset, phải đảm bảo kích thước đúng
- **Giải pháp**: 
```c
char buffer[BUFFER_SIZE];
memset(buffer, 0, BUFFER_SIZE);  /* ✓ Đúng */
ssize_t bytes = recv(socket_fd, buffer, BUFFER_SIZE - 1, 0);
buffer[bytes] = '\0';  /* ✓ Null-terminate */
```

### 2. SO_REUSEADDR

Trong `chat_utils.c`, Server thiết lập:
```c
int opt = 1;
setsockopt(server_socket, SOL_SOCKET, SO_REUSEADDR, 
           &opt, sizeof(opt));
```

**Lý do**: Sau khi Server tắt, cổng vẫn ở trạng thái `TIME_WAIT`. Với SO_REUSEADDR, có thể restart nhanh mà không phải chờ.

### 3. Full-Duplex Communication

Sử dụng 2 thread:
- **receive_messages()**: Thread nhận dữ liệu liên tục
- **send_messages()**: Thread gửi dữ liệu khi người dùng nhập

Điều này cho phép gửi và nhận đồng thời.

### 4. Cleanup An toàn

```c
void cleanup_socket(int *socket_fd) {
    if (socket_fd != NULL && *socket_fd != -1) {
        shutdown(*socket_fd, SHUT_RDWR);  /* Ngắt cả hai chiều */
        close(*socket_fd);                 /* Đóng socket */
        *socket_fd = -1;                   /* Đánh dấu là đóng */
    }
}
```

---

## Kiểm tra Bộ Nhớ

Sử dụng Valgrind để kiểm tra memory leak:

```bash
$ make check        # Chạy test với Valgrind
$ make check-server # Kiểm tra Server
$ make check-client # Kiểm tra Client
```

**Output mong muốn:**
```
==12345== HEAP SUMMARY:
==12345== in use at exit: 0 bytes in 0 blocks
==12345== total heap alloc was 1,024 bytes in 42 blocks
==12345== All heap blocks were freed -- no leaks are possible
```

---

## Kết luận

Chương trình chat này:
- ✅ Hỗ trợ LAN thực sự (Server dùng INADDR_ANY)
- ✅ Client nhập IP qua CLI
- ✅ Full-duplex communication
- ✅ Không có compiler warning
- ✅ Xử lý buffer safe
- ✅ Cleanup bộ nhớ an toàn
- ✅ Code tuân theo chuẩn C99

Có thể mở rộng thêm:
- Hỗ trợ group chat (server xử lý nhiều client)
- Mã hóa tin nhắn (SSL/TLS)
- Lưu log chat
- Giao diện người dùng (GUI)

---

**Tác giả**: Computer Networks Lab - LAN Socket Programming  
**Ngày**: 2026  
**Chuẩn**: C99, POSIX

