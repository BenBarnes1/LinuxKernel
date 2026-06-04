
"Tôi đang làm bài Lab Lập trình C trên Linux về Giao tiếp liên tiến trình (IPC - Inter-Process Communication). Hãy viết một ứng dụng Chat Client - Server chạy trên cùng một máy tính. Yêu cầu bắt buộc là sử dụng `mmap()` để tạo vùng nhớ chia sẻ làm kênh giao tiếp. Lịch sử chat phải được tự động lưu lại vào file text khi thoát ứng dụng. Gợi ý: Hãy define cố định độ dài mỗi lần ghi vào shared memory.

**Yêu cầu Kiến trúc & Thư mục:**
Tổ chức dự án theo chuẩn:

* `src/ipc_utils.h` & `src/ipc_utils.c`: Định nghĩa cấu trúc gói tin (Message struct) có kích thước cố định và các hàm tiện ích bọc `mmap()`, `munmap()`.
* `src/server.c`: Khởi tạo vùng nhớ chia sẻ, quản lý file lưu trữ, nhận tin nhắn từ Client và in ra, đồng thời có thể gửi phản hồi.
* `src/client.c`: Kết nối vào vùng nhớ chia sẻ, đọc input từ bàn phím và ghi vào `mmap`.
* `tests/test_ipc.c`: File Unit Test. Kiểm thử độc lập các hàm xử lý chuỗi (đóng gói tin nhắn vào struct cố định, kiểm tra cắt chuỗi nếu vượt quá giới hạn) và logic format dữ liệu khi ghi file lịch sử để đảm bảo không bị tràn bộ đệm (Buffer Overflow).
* `bin/`, `docs/BaoCao_IPC_Chat.md`, `Makefile`.

**1. Core Logic (Cơ chế Shared Memory & Đồng bộ):**

* **Định nghĩa kích thước cố định:** Trong `ipc_utils.h`, định nghĩa một `struct` với kích thước cố định cho mỗi lần ghi (Ví dụ: `char sender[32]; char message[256]; int is_new;`). Vùng nhớ mmap có thể là một struct đơn hoặc một mảng (Ring Buffer) chứa các struct này.
* **Cơ chế `mmap`:** Server sử dụng `open()` tạo/mở một file (VD: `chat_buffer.dat`), dùng `ftruncate()` để thiết lập kích thước, sau đó gọi `mmap()` với cờ `PROT_READ | PROT_WRITE` và `MAP_SHARED`. Client cũng mở file đó và map vào bộ nhớ.
* **Đồng bộ hóa (Synchronization):** Bắt buộc sử dụng POSIX Named Semaphores (`sem_open`) để khóa vùng nhớ khi tiến trình ghi/đọc, tránh Race Condition làm rác tin nhắn.
* **Lưu file lịch sử:** Sử dụng cơ chế bắt tín hiệu ngắt (Signal `SIGINT` - Ctrl+C). Khi nhận tín hiệu, tiến trình sẽ duyệt vùng nhớ `mmap` (hoặc cấu trúc bộ đệm đang giữ) để ghi toàn bộ lịch sử hội thoại ra file `chat_history.txt` (dùng `fprintf` hoặc `fwrite`) trước khi thoát.

**2. Fix triệt để Compiler Warnings (-Wall -Wextra -std=c99 -lrt -pthread):**

* Include đầy đủ các thư viện: `<sys/mman.h>`, `<fcntl.h>`, `<semaphore.h>`, `<signal.h>`, `<unistd.h>`, `<stdio.h>`, `<stdlib.h>`, `<string.h>`.
* Xử lý tín hiệu ngắt bằng `sigaction()` thay vì hàm `signal()` cũ để đảm bảo tính an toàn và chuẩn xác trên hệ thống Linux.

**3. Security & Error Handling (Bắt lỗi & Quản lý tài nguyên):**

* Kiểm tra `mmap` trả về: Phải so sánh kết quả với `MAP_FAILED`. Nếu lỗi, in ra `perror()` và thoát an toàn.
* **Dọn dẹp IPC:** Đây là phần bắt buộc. Khi thoát ứng dụng (qua tín hiệu `SIGINT`), phải gọi `munmap()`, `close()` file descriptor, và dùng `sem_unlink()` để xóa Semaphore khỏi hệ thống. Không được để lại rác IPC gây lỗi Deadlock cho các lần chạy sau.

**4. Makefile & Báo cáo:**

* **Makefile:** Cờ biên dịch `gcc -Wall -Wextra -std=c99 -g`, link thư viện `-lrt` (cho IPC trên Linux) và `-lpthread` (cho Semaphore). Có các target `make server`, `make client`, `make test`, `make clean`.
* **docs/BaoCao_IPC_Chat.md:** * Giải thích lý do tại sao IPC qua Shared Memory (`mmap`) lại nhanh hơn so với TCP/UDP Socket khi chạy trên cùng một máy (Loopback).
* Phân tích cách thiết kế struct kích thước cố định giúp tránh phân mảnh bộ nhớ chia sẻ.
* Vẽ sơ đồ hoặc trình bày luồng hoạt động của Semaphore (tiến trình nào chờ, tiến trình nào báo hiệu) khi Client và Server giao tiếp."


Một vài lưu ý kỹ thuật khi triển khai bài này trên Linux:
mmap File-backed vs Anonymous: Prompt này mình đang hướng AI dùng File-backed mmap (map một file thực trên ổ cứng vào RAM). Bản thân việc này đã tự động sao lưu dữ liệu xuống file đó bởi hệ điều hành. Tuy nhiên, để đúng yêu cầu "lưu file text khi thoát", AI sẽ cần trích xuất các chuỗi từ vùng nhớ đó và ghi ra một file text định dạng đọc được (human-readable) ở bước dọn dẹp tín hiệu SIGINT.

Cờ biên dịch: Nhớ nhắc AI hoặc kiểm tra kỹ Makefile xem có thư viện -lrt chưa. Các hệ thống Linux (như Ubuntu bạn hay dùng) thường yêu cầu cờ này khi làm việc với shm_open hoặc các hàm IPC chuẩn POSIX.
