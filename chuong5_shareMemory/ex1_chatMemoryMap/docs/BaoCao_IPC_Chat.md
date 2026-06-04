# Báo cáo IPC Chat với mmap và Semaphore

## 1. Mục tiêu
Xây dựng ứng dụng chat client-server chạy trên cùng một máy, sử dụng `mmap()` để chia sẻ vùng nhớ giữa hai tiến trình và POSIX named semaphore để đồng bộ truy cập.

## 2. Thiết kế hệ thống

- `src/ipc_utils.h` và `src/ipc_utils.c` định nghĩa cấu trúc `ChatMessage` với kích thước cố định và struct `ChatBuffer` chứa vòng đệm cố định 128 tin nhắn.
- `src/server.c` khởi tạo file chia sẻ `chat_buffer.dat`, map vào bộ nhớ và tạo semaphore `/chat_ipc_sem`.
- `src/client.c` kết nối vào file chia sẻ và semaphore đã tạo bởi server.
- Cả hai tiến trình đều viết/đọc qua cùng một vòng đệm và đánh dấu `is_new` để thông báo tin nhắn mới.
- Khi nhận `SIGINT`, tiến trình sẽ ghi toàn bộ lịch sử khỏi vùng nhớ chia sẻ ra file text `chat_history.txt`.

## 3. Tại sao mmap nhanh hơn TCP/UDP trên cùng một máy

- TCP/UDP phải đi qua stack mạng, xử lý gói, kiểm tra giao thức và nhân bản dữ liệu giữa các bộ đệm kernel.
- `mmap()` ánh xạ trực tiếp một vùng bộ nhớ chia sẻ giữa các tiến trình. Dữ liệu được truy cập trực tiếp thay vì phải copy nhiều lần.
- Khi chạy trên cùng một máy, overhead của socket loopback thường cao hơn đáng kể so với truy cập chung vùng nhớ được chia sẻ.

## 4. Thiết kế struct kích thước cố định

- `ChatMessage` có `char sender[32]` và `char message[256]`.
- Sử dụng kích thước cố định giúp tránh phân mảnh bộ nhớ trong vùng chia sẻ.
- Dữ liệu dễ căn chỉnh và dễ tính toán chỉ số trong vòng đệm.
- `pack_message()` đảm bảo chuỗi luôn được null-terminated và cắt bớt nếu vượt quá kích thước.

## 5. Luồng Semaphore

1. Server tạo semaphore với `sem_open(IPC_SEM_NAME, O_CREAT, 0600, 1)`.
2. Client mở lại cùng tên semaphore.
3. Mỗi khi đọc/ghi, tiến trình sẽ gọi `sem_wait()` trước để khóa, và `sem_post()` sau khi xong.
4. Semaphore bảo vệ vùng nhớ khỏi race condition khi hai tiến trình cùng cập nhật chỉ số `write_index` và nội dung tin nhắn.
5. Khi server thoát, nó gọi `sem_unlink()` để xóa semaphore khỏi hệ thống.

## 6. Kết luận
Giải pháp này đáp ứng yêu cầu của bài lab: chia sẻ vùng nhớ bằng `mmap`, đồng bộ bằng POSIX named semaphore, xử lý tín hiệu `SIGINT`, và lưu lịch sử chat ra file text. Thiết kế vòng đệm cố định giúp đảm bảo bộ nhớ chia sẻ ổn định và an toàn trong quá trình chạy.
