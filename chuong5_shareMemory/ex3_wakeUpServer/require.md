Tôi đang làm bài Lab Lập trình C trên Linux về Giao tiếp liên tiến trình (IPC). Hãy viết một chương trình giả lập mô hình Client - Server chạy trên 2 tiến trình độc lập (tuyệt đối không sử dụng fork()). Giữa 2 chương trình chia sẻ chung một vùng nhớ (Shared Memory được tạo bởi Server).

Yêu cầu Kiến trúc & Thư mục:
Tổ chức dự án theo chuẩn:

src/ipc_utils.h & src/ipc_utils.c: Định nghĩa cấu trúc dữ liệu chung, các hàm bọc (wrapper) tạo/mở Shared Memory.

src/server.c: Tạo Shared Memory, ghi PID của chính nó ra để Client biết, sau đó đưa tiến trình vào trạng thái ngủ (Sleep). Khi bị đánh thức bởi Signal, đọc dữ liệu và ghi vào log file.

src/client.c: Kết nối vào Shared Memory, đọc thông tin từ user (tên, tuổi), ghi vào vùng nhớ và gửi Signal đánh thức Server.

tests/test_ipc_signal.c: File Unit Test để kiểm thử hàm đóng gói dữ liệu vào struct và hàm định dạng chuỗi log trước khi ghi ra file.

bin/, docs/BaoCao_Signal_SHM.md, Makefile.

1. Core Logic (Shared Memory & Signal Synchronization):

Cấu trúc dữ liệu: Bắt buộc sử dụng struct theo đúng yêu cầu:

C
struct data {
    char name[25];
    int tuoi;
};
Gợi ý thiết kế vùng nhớ: Nên bọc struct data này vào một struct lớn hơn chứa PID của Server (VD: struct shared_block { pid_t server_pid; struct data payload; };) để Server có thể lưu PID của nó vào đây ngay khi khởi động, giúp Client đọc được và biết cần gửi Signal cho ai.

Cơ chế Ngủ/Thức (Server): Server sử dụng hàm pause() hoặc sigsuspend() để đưa tiến trình vào trạng thái ngủ đông, không ăn CPU.

Gửi Signal (Client): Client sử dụng hàm kill(server_pid, SIGUSR1) để phát tín hiệu đánh thức Server sau khi đã ghi xong struct data vào Shared Memory.

2. Fix triệt để Compiler Warnings (-Wall -Wextra -std=gnu99):

Sử dụng cờ -std=gnu99 và #define _GNU_SOURCE ở đầu các file .c để đảm bảo hệ thống nhận diện đầy đủ các hàm POSIX (như sigaction, kill, ftruncate).

Include đầy đủ <sys/mman.h>, <sys/stat.h>, <fcntl.h>, <signal.h>, <unistd.h>, <stdio.h>, <stdlib.h>, <string.h>.

3. Security & Async-Signal-Safety (Cực kỳ quan trọng):

Xử lý Signal an toàn: Trong hàm signal handler xử lý SIGUSR1 của Server, tuyệt đối không được gọi các hàm như printf(), fopen(), hay fprintf() vì chúng không an toàn (Not async-signal-safe). Handler chỉ nên làm một việc duy nhất là thay đổi một cờ trạng thái kiểu volatile sig_atomic_t awake = 1;. Việc mở file log và ghi log (fprintf) phải được thực hiện ở vòng lặp main sau khi pause() bị ngắt.

Kiểm tra tràn bộ đệm khi Client nhập chuỗi name (chỉ cho phép tối đa 24 ký tự + \0).

Dọn dẹp: Bắt thêm SIGINT (Ctrl+C). Khi thoát phải munmap, shm_unlink và đóng các file descriptor sạch sẽ.

4. Makefile & Báo cáo:

Makefile: Cờ biên dịch gcc -Wall -Wextra -std=gnu99 -g, link thư viện -lrt (cho shm). Có các target make server, make client, make test, make clean.

docs/BaoCao_Signal_SHM.md: * Giải thích lý do tại sao không nên dùng printf hay ghi file trực tiếp bên trong Signal Handler.

Phân biệt sự khác nhau giữa vòng lặp vô hạn thông thường (while(1) {}) và vòng lặp có sử dụng pause() về mặt tiêu thụ tài nguyên CPU."