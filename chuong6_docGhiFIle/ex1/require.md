Dưới đây là mẫu prompt đã được tinh chỉnh lại theo đúng cấu trúc 3 bài tập riêng biệt. Mẫu này sẽ yêu cầu AI sinh ra 3 file mã nguồn độc lập, một hệ thống Makefile chung để biên dịch tất cả, và báo cáo phân tích sâu triết lý "Everything is a file" của Linux.

Bạn chỉ cần copy toàn bộ đoạn dưới đây và gửi cho Copilot/ChatGPT:

---

**Prompt:**

"Tôi đang làm bài Lab Lập trình C trên Linux thuộc chương 'Đọc/Ghi file'. Đề bài thực chất gồm 3 yêu cầu riêng biệt, đại diện cho 3 cách giao tiếp file cơ bản trên Linux: (1) Regular File, (2) Directory File và (3) Device File (Giao tiếp Kernel Driver).
Mã nguồn của driver (`misc-module.c`) đã có sẵn, tôi chỉ cần xây dựng User-space Apps để test.

Hãy viết mã nguồn C và thiết lập dự án theo cấu trúc chia tách rõ ràng 3 bài tập.

**Yêu cầu Kiến trúc & Thư mục:**
Tổ chức dự án tạo ra 3 file thực thi (executable) độc lập:

* `src/ex1_file_seek.c`: Ứng dụng tạo file text và đọc file từ một vị trí lùi/tiến bất kỳ.
* `src/ex2_dir_list.c`: Ứng dụng duyệt một thư mục có đường dẫn cố định, in ra thông tin chi tiết các file con.
* `src/ex3_driver_test.c`: Ứng dụng giao tiếp đọc/ghi với `/dev/misc-module`.
* `module/Makefile`: Makefile riêng để biên dịch `misc-module.c` thành `.ko` (Kernel Module).
* `tests/test_fs.c`: File Unit Test dùng chung cho cả dự án (test đọc/ghi file thông thường, test bắt lỗi thư mục).
* `bin/`, `docs/BaoCao_Linux_FileIO.md`, `Makefile` (ở thư mục gốc để biên dịch phần User-space).

**1. Core Logic cho từng bài:**

* **Bài 1 (`ex1_file_seek.c`):** Sử dụng các hàm System Call cấp thấp `open()`, `write()`, `lseek()`, và `read()`. Ghi một chuỗi dài vào file. Sau đó dùng `lseek()` dịch chuyển con trỏ file tới một offset ngẫu nhiên (ví dụ byte thứ 5) và đọc dữ liệu từ đó in ra màn hình.
* **Bài 2 (`ex2_dir_list.c`):** Sử dụng `opendir()`, `readdir()` và `stat()`. Đường dẫn thư mục được `#define TARGET_DIR "/tmp"` trong code. Bỏ qua thư mục `.` và `..`. Phải dùng `snprintf()` ghép `TARGET_DIR` với tên file con để truyền vào `stat()`. In ra console định dạng bảng: `Tên File | Size (Bytes) | Thời gian sửa đổi (Format YYYY-MM-DD HH:MM:SS)`.
* **Bài 3 (`ex3_driver_test.c`):** Mở thiết bị `/dev/misc-module` bằng `open()`. Ghi vào đó chuỗi "Hello Kernel", sau đó lập tức gọi `read()` để đọc xem Kernel xử lý và trả về gì. In kết quả ra màn hình.

**2. Fix triệt để Compiler Warnings (-Wall -Wextra -std=gnu99):**

* Khai báo `#define _GNU_SOURCE` ở đầu các file.
* Include đầy đủ: `<fcntl.h>`, `<unistd.h>`, `<dirent.h>`, `<sys/stat.h>`, `<time.h>`, `<stdio.h>`, `<stdlib.h>`, `<string.h>`.
* Xử lý thời gian từ `stat.st_mtime` bằng `localtime()` và `strftime()` cẩn thận để không bị cảnh báo ép kiểu.

**3. Security & Error Handling (Bắt lỗi hệ thống):**

* Kiểm tra giá trị trả về của MỌI system call (`open`, `read`, `write`, `opendir`, `stat`). Nếu trả về `-1` hoặc `NULL`, phải gọi `perror()` in ra thông báo lỗi chi tiết và dùng `exit(EXIT_FAILURE)`.
* **Bắt lỗi Permission (Bài 3):** Rất dễ gặp lỗi Permission Denied khi `open("/dev/misc-module")`. Nếu `open` thất bại, hãy in thêm một dòng nhắc nhở thân thiện: *"Bạn đã load driver bằng insmod và cấp quyền (chmod 666) cho file /dev/misc-module chưa?"*.
* Không được để xảy ra tình trạng rò rỉ (leak) file descriptor. Luôn gọi `close()` hoặc `closedir()` trước khi chương trình kết thúc.

**4. Makefile & Báo cáo:**

* **Makefile (User-space):** Có các target `make all` (build ra `bin/ex1`, `bin/ex2`, `bin/ex3`), `make test` (build và chạy Unit test), `make clean`.
* **docs/BaoCao_Linux_FileIO.md:**
* Phân tích triết lý *"Everything is a file"* của Linux thông qua 3 bài tập này (File thường, Thư mục, và Thiết bị ngoại vi đều dùng chung hàm `open`/`read`/`write`).
* Trình bày chi tiết Step-by-step cách compile Driver, lệnh `sudo insmod` để load, cách kiểm tra module bằng `dmesg` hoặc `lsmod`, và cách gỡ bằng `rmmod`."



---

### Cách sử dụng Prompt này:

Khi AI trả về code, nó sẽ cấp cho bạn một hệ thống hoàn chỉnh. Thay vì chạy một cục `main` rối rắm, mỗi lần bạn muốn test một tính năng, bạn chỉ cần gọi file thực thi tương ứng:

* Gõ `./bin/ex1` để test hàm dịch chuyển con trỏ `lseek`.
* Gõ `./bin/ex2` để test tính năng duyệt thư mục.
* Gõ `./bin/ex3` để test giao tiếp Kernel (nhớ phải chạy lệnh `make` trong thư mục module và `insmod` driver trước nhé).