
---

**Prompt:**

"Tôi đang làm bài Lab Lập trình C trên Linux về Đa luồng (Multithreading) trong tính toán hiệu năng cao. Hãy viết một chương trình sinh ra 10 ma trận kích thước 200x200 và thực hiện nhân 10 ma trận đó với nhau (chuỗi phép nhân) sử dụng Multithread.

**Yêu cầu Kiến trúc & Thư mục:**
Tổ chức dự án theo chuẩn:

* `src/matrix_utils.h` & `src/matrix_utils.c`: Các hàm cấp phát/giải phóng bộ nhớ cho ma trận, sinh số ngẫu nhiên cho ma trận.
* `src/thread_mul.h` & `src/thread_mul.c`: Logic nhân 2 ma trận với nhau sử dụng đa luồng (chia đều các hàng của ma trận kết quả cho các thread tính toán).
* `src/main.c`: Pipeline chính. Khởi tạo mảng 10 ma trận, thực hiện nhân tích lũy (VD: $R_1 = M_1 \times M_2$, $R_2 = R_1 \times M_3$...) hoặc nhân theo cặp (Divide & Conquer).
* `tests/test_matrix.c`: File Unit Test (kiểm tra phép nhân ma trận nhỏ 3x3 để đảm bảo thuật toán đa luồng tính toán đúng).
* `bin/`, `docs/BaoCao_MatrixThread.md`, `Makefile`.

**1. Core Logic (Phân chia tính toán và Quản lý bộ nhớ):**

* **Cấp phát động (Heap Memory):** Tuyệt đối không khai báo mảng tĩnh dạng `int M[200][200]` cục bộ để tránh lỗi Stack Overflow. Bắt buộc dùng con trỏ cấp phát động (`malloc`/`calloc`) mảng 2 chiều hoặc mảng 1 chiều mô phỏng 2 chiều.
* **Chiến lược Đa luồng (Data Parallelism):** Khi nhân 2 ma trận $A \times B = C$, hãy chia nhỏ công việc theo *Hàng (Row)*. Ví dụ: Nếu dùng 4 threads, Thread 1 sẽ tính toán 50 hàng đầu tiên của ma trận $C$, Thread 2 tính 50 hàng tiếp theo...
* **Pipeline nhân 10 ma trận:** Thiết kế luồng xử lý đồng bộ hợp lý để nhân chuỗi 10 ma trận. Cần đảm bảo ma trận trung gian (kết quả của phép nhân trước) được sử dụng đúng cho phép nhân sau.

**2. Fix triệt để Compiler Warnings (-Wall -Wextra -std=c99 -pthread):**

* Sử dụng thư viện POSIX Threads (`<pthread.h>`).
* Include đầy đủ `<stdio.h>`, `<stdlib.h>`, `<time.h>`.
* Truyền tham số vào thread bằng một `struct` chứa các thông tin: con trỏ ma trận A, B, C, chỉ số hàng bắt đầu (`start_row`), và chỉ số hàng kết thúc (`end_row`). Ép kiểu cẩn thận từ `void *`.

**3. Security & Error Handling (Bắt lỗi & Quản lý tài nguyên):**

* **Bắt lỗi Memory:** Phải kiểm tra con trỏ trả về của TẤT CẢ các lệnh `malloc()`. Nếu trả về `NULL`, in lỗi ra `stderr` và dọn dẹp bộ nhớ đã cấp phát rồi thoát.
* **Memory Leak:** Phải có hàm dọn dẹp, gọi `free()` cho toàn bộ 10 ma trận ban đầu và các ma trận trung gian sinh ra trong quá trình tính toán. Sử dụng Valgrind không được phép báo rò rỉ bộ nhớ.
* Bắt lỗi `pthread_create()` và gọi `pthread_join()` đầy đủ để gom kết quả.

**4. Makefile & Báo cáo:**

* **Makefile:** Biên dịch với `gcc -Wall -Wextra -std=c99 -O3`, link thư viện `-lpthread`. Bật cờ tối ưu `-O3` để CPU tính toán ma trận nhanh hơn.
* **docs/BaoCao_MatrixThread.md:** * Vẽ sơ đồ hoặc giải thích cách chia tải (Workload distribution) giữa các threads.
* Đánh giá chi phí (Overhead) của việc tạo Thread: Giải thích vì sao không nên tạo một thread mới cho mỗi điểm ảnh (pixel/cell) của ma trận kết quả, mà phải chia theo cụm (Block/Row).
* (Tùy chọn) Bàn luận ngắn về Cache Locality ảnh hưởng thế nào đến tốc độ nhân ma trận."



---

### Một lưu ý nhỏ khi chạy và kiểm thử:

* Với bài toán nhân ma trận nhiều lần, giá trị trong ma trận có thể tăng lên rất nhanh. Nếu bạn dùng kiểu `int`, phép nhân 10 ma trận 200x200 có nguy cơ bị tràn số (Integer Overflow). Trong prompt mình không ép kiểu dữ liệu cứng, nhưng bạn có thể cân nhắc dặn thêm AI sử dụng kiểu `double` hoặc sinh các giá trị ngẫu nhiên rất nhỏ (ví dụ: số thực từ 0.0 đến 1.0) cho 10 ma trận ban đầu.