"Tôi đang làm bài Lab Lập trình C trên Linux về Giao tiếp liên tiến trình (IPC - Inter-Process Communication). Hãy viết một ứng dụng Chat Client - Server chạy trên cùng một máy tính. Yêu cầu bắt buộc là sử dụng Shared Memory (khuyến nghị dùng POSIX shm_open hoặc System V shmget/shmat) để tạo vùng nhớ chia sẻ làm kênh giao tiếp.

Yêu cầu Kiến trúc & Thư mục:
Tổ chức dự án theo chuẩn:

src/shm_utils.h & src/shm_utils.c: Định nghĩa cấu trúc gói tin (Message struct) có kích thước cố định và các hàm tiện ích khởi tạo/hủy Shared Memory.

src/server.c: Khởi tạo vùng Shared Memory, chờ kết nối, nhận tin nhắn từ Client và in ra màn hình, có thể gửi phản hồi.

src/client.c: Kết nối vào Shared Memory đã có, đọc input từ bàn phím và ghi vào vùng nhớ chung.

tests/test_shm.c: File Unit Test. Dùng để kiểm thử độc lập các logic xử lý chuỗi (đóng gói tin nhắn vào struct cố định, kiểm tra giới hạn buffer) và mô phỏng việc đọc/ghi trên một mảng byte giả lập vùng nhớ chung.

bin/, docs/BaoCao_SharedMemory.md, Makefile.

1. Core Logic (Cơ chế Shared Memory & Đồng bộ):

Định nghĩa kích thước cố định: Trong shm_utils.h, định nghĩa một struct với kích thước cố định cho mỗi lần ghi (Ví dụ: char sender[32]; char message[256]; int status;).

Cơ chế Shared Memory: * Nếu dùng POSIX: Server gọi shm_open() tạo memory object, ftruncate() để set kích thước, rồi mmap() vào không gian nhớ.

Nếu dùng System V: Sử dụng shmget() để tạo ID, shmat() để gắn vào tiến trình.

Đồng bộ hóa (Synchronization): Bắt buộc sử dụng POSIX Named Semaphores (sem_open) (hoặc System V Semaphore) để khóa vùng găng (Critical Section) khi Server hoặc Client thực hiện thao tác đọc/ghi, ngăn chặn triệt để Race Condition.

2. Fix triệt để Compiler Warnings (-Wall -Wextra -std=c99 -lrt -pthread):

Include đầy đủ các thư viện IPC tương ứng: <sys/mman.h>, <sys/stat.h>, <fcntl.h> (cho POSIX) hoặc <sys/ipc.h>, <sys/shm.h> (cho System V), cùng với <semaphore.h>, <stdio.h>, <stdlib.h>, <string.h>.

Kiểm tra chặt chẽ việc ép kiểu con trỏ khi map Shared Memory vào struct.

3. Security & Error Handling (Bắt lỗi & Quản lý tài nguyên):

Kiểm tra kết quả trả về của tất cả các hàm IPC. Nếu lỗi (ví dụ trả về -1 hoặc MAP_FAILED), in ra perror() và thoát an toàn.

Dọn dẹp IPC: Cực kỳ quan trọng. Phải bắt tín hiệu ngắt (SIGINT - Ctrl+C) bằng sigaction(). Khi thoát, bắt buộc phải detach/unmap vùng nhớ, đóng file descriptor, và gọi shm_unlink() (hoặc shmctl với IPC_RMID) để xóa Shared Memory. Đồng thời gọi sem_unlink() để xóa Semaphore khỏi hệ thống.

4. Makefile & Báo cáo:

Makefile: Cờ biên dịch gcc -Wall -Wextra -std=c99 -g, link thư viện -lrt (bắt buộc trên Linux cho POSIX shm) và -lpthread. Có các target make server, make client, make test, make clean.

docs/BaoCao_SharedMemory.md: * Phân biệt rõ sự khác nhau giữa việc dùng Shared Memory (shm_open) so với dùng Pipes hoặc Message Queues trong Linux.

Trình bày vòng đời của vùng nhớ Shared Memory từ lúc tiến trình Server tạo ra cho đến khi bị hủy hoàn toàn trong hệ thống (kernel)."