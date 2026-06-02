"Tôi đang làm bài Lab Lập trình C trên Linux về Đa luồng (Multithreading) và Đồng bộ hóa (Synchronization). Hãy viết một chương trình tạo ra 3 thread, các thread lần lượt tăng một biến chung thêm 1 đơn vị và ghi giá trị mới vào 1 trong 2 file output. Bắt buộc sử dụng Semaphore để đồng bộ.

Yêu cầu Kiến trúc & Thư mục:
Tổ chức dự án theo chuẩn:

src/sync_utils.h & src/sync_utils.c: Chứa các hàm khởi tạo/hủy Semaphore, File pointer và biến đếm chung (Shared variable).

src/main.c: Chứa logic main, khởi tạo 3 luồng và phân luồng công việc.

tests/test_concurrency.c: File Unit Test (kiểm tra xem file output có bị mất dòng, trùng số hoặc nhảy số do Race Condition không).

bin/, docs/BaoCao_Semaphore.md, Makefile.

1. Core Logic (Cơ chế đồng bộ và phân luồng):

Tạo Thread: Sử dụng POSIX Threads (<pthread.h>) tạo đúng 3 luồng hoạt động đồng thời.

Cơ chế luân phiên (Turn-taking): Yêu cầu 3 thread phải chạy lần lượt theo thứ tự (ví dụ: Thread 1 -> Thread 2 -> Thread 3 -> Thread 1...) hoặc đảm bảo Mutual Exclusion tuyệt đối khi tăng biến chung. Cần thiết lập đúng số lượng mảng Semaphore (<semaphore.h>) để điều phối việc này.

Ghi File: Ghi giá trị vừa tăng vào 1 trong 2 file (VD: output1.txt và output2.txt). Áp dụng logic phân loại rõ ràng (ví dụ: số chẵn ghi file 1, số lẻ ghi file 2, hoặc thread 1&2 ghi file 1, thread 3 ghi file 2). Mở file ở chế độ append ("a").

2. Fix triệt để Compiler Warnings (-Wall -Wextra -std=c99 -pthread):

Include đầy đủ các thư viện: <stdio.h>, <stdlib.h>, <pthread.h>, <semaphore.h>, <unistd.h>.

Ép kiểu (void)arg; trong hàm thực thi của thread để tránh lỗi unused parameter nếu không dùng đến tham số truyền vào.

Biến đếm chung cần được bảo vệ cẩn thận, tránh hiện tượng cache không đồng nhất giữa các core CPU.

3. Security & Error Handling (Bắt lỗi chặt chẽ):

Kiểm tra giá trị trả về của mọi lệnh gọi hệ thống: pthread_create(), sem_init(), pthread_join().

Kiểm tra con trỏ file sau khi fopen(). Nếu lỗi phải báo ra stderr và thoát an toàn.

Memory & Resource Leak: Bắt buộc dọn dẹp tài nguyên trước khi kết thúc: sem_destroy(), fclose(), và pthread_join() để chờ các luồng hoàn tất.

4. Makefile & Báo cáo:

Makefile: Biên dịch bằng gcc -Wall -Wextra -std=c99 -g, bắt buộc link với cờ -lpthread (cho Linux). Có các lệnh make, make clean, make test.

docs/BaoCao_Semaphore.md: * Giải thích rõ nguyên lý hoạt động của Semaphore trong code (Wait/Post hoạt động ra sao để khóa biến chung).

Phân tích hiện tượng Race Condition là gì và đoạn code nào đã ngăn chặn nó.

Tại sao việc ghi vào file cần được đưa vào vùng găng (Critical Section) cùng với thao tác tăng biến."