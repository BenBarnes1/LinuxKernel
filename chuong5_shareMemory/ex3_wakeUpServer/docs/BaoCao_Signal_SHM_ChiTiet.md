# BÁO CÁO BÀI TẬP: GIAO TIẾP LIÊN TIẾN TRÌNH (IPC) BẰNG SHARED MEMORY VÀ SIGNAL

## 1. Bảng các từ viết tắt (Abbreviations)
| Viết tắt | Tiếng Anh | Giải nghĩa tiếng Việt |
| :--- | :--- | :--- |
| **IPC** | Inter-Process Communication | Giao tiếp liên tiến trình. Cơ chế cho phép các tiến trình độc lập trao đổi dữ liệu. |
| **SHM** | Shared Memory | Bộ nhớ chia sẻ. Vùng RAM dùng chung giữa các tiến trình. |
| **PID** | Process ID | Mã định danh duy nhất của một tiến trình đang chạy do HĐH cấp. |
| **POSIX** | Portable Operating System Interface | Chuẩn giao diện HĐH (Linux/Unix tuân theo chuẩn này). |
| **SIGUSR1** | User-defined Signal 1 | Tín hiệu do người dùng tự định nghĩa để tùy ý sử dụng. |
| **SIGINT** | Interrupt Signal | Tín hiệu ngắt (phát ra khi người dùng nhấn Ctrl+C). |

---

## 2. Cơ sở lý thuyết

### 2.1. Shared Memory (Bộ nhớ chia sẻ)
Trong Linux, mỗi tiến trình hoạt động trong một không gian bộ nhớ ảo (Virtual Memory) hoàn toàn độc lập, tiến trình này không thể đọc/ghi trực tiếp vào RAM của tiến trình khác. 
Shared Memory là cơ chế IPC nhanh nhất vì nó cho phép ánh xạ (map) một vùng nhớ vật lý chung vào không gian bộ nhớ ảo của nhiều tiến trình. Sau khi ánh xạ, các tiến trình có thể đọc/ghi dữ liệu vào vùng này với tốc độ ngang bằng đọc/ghi RAM nội bộ, không phải đi qua Kernel.

### 2.2. Tín hiệu hệ thống (Signals)
Signal là một dạng ngắt phần mềm (software interrupt) được HĐH sử dụng để thông báo cho tiến trình biết một sự kiện vừa xảy ra. Trong bài toán này, thay vì dùng vòng lặp vô hạn `while(1)` để liên tục kiểm tra xem có dữ liệu mới hay không (gây tốn 100% CPU), ta sử dụng kỹ thuật **Sleep/Wakeup**:
* **Sleep:** Tiến trình Server gọi `pause()`, đưa CPU về trạng thái nghỉ (0% CPU utilization).
* **Wakeup:** Client dùng hàm `kill()` bắn tín hiệu `SIGUSR1` sang Server. Ngay lập tức HĐH sẽ đánh thức Server dậy để xử lý dữ liệu.

### 2.3. Nguyên tắc Async-Signal-Safety
Một quy tắc tối quan trọng trong lập trình hệ thống: **Tuyệt đối không sử dụng các hàm không an toàn (Not async-signal-safe) bên trong hàm xử lý ngắt (Signal Handler).**
* Các hàm như `printf()`, `malloc()`, `fopen()`, `fprintf()` nội bộ có sử dụng cơ chế khóa (Mutex Lock). Nếu chương trình chính đang gọi `printf` mà bị ngắt, rồi hàm ngắt lại gọi `printf` tiếp, nó sẽ gây ra hiện tượng **Deadlock** làm treo vĩnh viễn chương trình.
* **Cách giải quyết:** Hàm `sigusr1_handler` chỉ đơn thuần thay đổi giá trị của một cờ trạng thái (`awake = 1`), biến này phải được khai báo kiểu `volatile sig_atomic_t` để đảm bảo tính nguyên tử (atomic) trên thanh ghi CPU.

---

## 3. Danh sách các hàm hệ thống (System Calls) sử dụng

1.  **`shm_open()`**: Tạo mới hoặc mở một đối tượng Shared Memory theo chuẩn POSIX.
2.  **`ftruncate()`**: Cắt/Định hình kích thước cho vùng nhớ Shared Memory vừa tạo.
3.  **`mmap()`**: Ánh xạ vùng Shared Memory vào không gian địa chỉ của tiến trình để con trỏ C có thể thao tác.
4.  **`munmap()`**: Hủy ánh xạ bộ nhớ (Dọn dẹp).
5.  **`shm_unlink()`**: Xóa hoàn toàn đối tượng Shared Memory khỏi hệ thống (thường nằm ở `/dev/shm/`).
6.  **`sigaction()`**: Đăng ký hàm xử lý (handler) cho một tín hiệu (Signal) cụ thể. An toàn và chuẩn xác hơn hàm `signal()` cũ.
7.  **`kill(pid, sig)`**: Gửi một tín hiệu `sig` đến tiến trình có mã định danh `pid`. 
8.  **`pause()`**: Đình chỉ tiến trình hiện tại cho đến khi nhận được một tín hiệu (Signal).

---

## 4. Phân tích luồng chạy của chương trình (Execution Flow)

### Bước 1: Khởi tạo Server
1. Server đăng ký các hàm bắt tín hiệu (`SIGUSR1` và `SIGINT`).
2. Server gọi `shm_create()` tạo vùng nhớ chung có tên `/signal_shm_data`.
3. Server lấy `PID` của chính nó thông qua hàm `getpid()` và ghi vào trường `server_pid` trong struct của Shared Memory.
4. Server tiến vào vòng lặp vô hạn, gọi `pause()` và chuyển sang trạng thái ngủ (Sleep).

### Bước 2: Client kết nối và nhập liệu
1. Client khởi động, gọi `shm_open_existing()` để mở lại vùng nhớ Server đã tạo.
2. Client đọc `server_pid` từ Shared Memory để biết mục tiêu cần đánh thức.
3. Client chờ người dùng nhập thông tin (Tên, Tuổi) qua `stdin`.
4. Client sao chép dữ liệu vừa nhập vào cấu trúc `payload` trên Shared Memory bằng `strncpy()`.

### Bước 3: Đồng bộ và Xử lý dữ liệu
1. Client set cờ `is_new_data = 1` trên Shared Memory.
2. Client gọi `kill(server_pid, SIGUSR1)` để gửi tín hiệu.
3. Server bị ngắt, nhảy vào hàm `sigusr1_handler`, set cờ nội bộ `awake = 1`.
4. Hàm `pause()` của Server kết thúc. Nó kiểm tra thấy `awake == 1` và `is_new_data == 1`.
5. Server tiến hành in ra màn hình và dùng `fopen()`, `fprintf()` ghi dữ liệu vào file `server_log.txt`.
6. Xử lý xong, Server reset cờ, in thông báo và lại gọi `pause()` để đi ngủ.

### Bước 4: Dọn dẹp (Teardown)
Khi người dùng bấm `Ctrl+C` tại Server, tín hiệu `SIGINT` phát ra. Vòng lặp `while(running)` bị phá vỡ. Server gọi hàm `cleanup()`, ngắt ánh xạ `munmap()` và xóa sạch rác IPC bằng `shm_unlink()`, đảm bảo an toàn tài nguyên bộ nhớ cho hệ điều hành.

---

## 5. Tổng kết
Việc kết hợp Shared Memory và Signal mang lại hiệu năng tối đa do tốc độ ghi RAM trực tiếp và Server không lãng phí CPU. Tuy nhiên, kiến trúc này có nhược điểm: Nếu có 2 Client cùng nhập liệu và gửi Signal quá sát nhau (mili-giây), cấu trúc dữ liệu có thể bị ghi đè (Race Condition). Để khắc phục ở quy mô lớn hơn, người ta bắt buộc phải dùng Semaphore hoặc Mutex kết hợp với Shared Memory.
EOF