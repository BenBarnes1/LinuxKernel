

**Prompt:**

"Tôi đang làm bài Lab Lập trình C trên Linux về Triển khai Hệ thống (System Deployment) và Đóng gói Ứng dụng (Packaging). Hãy viết một hệ thống bao gồm: một ứng dụng mẫu (có binary, thư viện động .so, file config), một chương trình `setup.c` để cài đặt, và một chương trình `uninstall.c` để gỡ bỏ.

**Yêu cầu Kiến trúc & Thư mục:**
Tổ chức dự án theo chuẩn:

* `src/main_app.c`: Ứng dụng chính (đọc config và gọi hàm từ thư viện).
* `lib/my_lib.c` & `lib/my_lib.h`: Mã nguồn để build thành Shared Library (`.so`).
* `config/app.conf`: File cấu hình mẫu.
* `installer/setup.c`: Chương trình cài đặt. Tạo thư mục đích, copy binary, thư viện và config vào đúng vị trí của hệ thống.
* `installer/uninstall.c`: Chương trình gỡ cài đặt. Xóa các file và thư mục đã cài.
* `tests/test_install.c`: Chương trình test tự động kiểm tra xem các file đã nằm đúng vị trí trong hệ thống và có quyền (permission) chuẩn chưa.
* `bin/`, `build/`, `docs/README.md`, `Makefile` (root).

**1. Core Logic (Cơ chế Install/Uninstall bằng System Call):**

* **Vị trí cài đặt (Target Paths):** Theo tiêu chuẩn Linux:
* Binary: Cài vào `/opt/myapp/bin/`
* Library: Cài vào `/opt/myapp/lib/`
* Config: Cài vào `/etc/myapp/`


* **Logic `setup.c`:** * KHÔNG sử dụng `system("cp ...")`. Bắt buộc tự viết một hàm `copy_file(const char *src, const char *dest)` sử dụng `open()`, `read()`, `write()` hoặc hàm `sendfile()` của Linux.
* Sử dụng `mkdir()` với mode `0755` để tạo các thư mục đích nếu chưa có.
* Sử dụng `chmod()` để cấp quyền thực thi (executable) cho file binary sau khi copy.


* **Logic `uninstall.c`:**
* Sử dụng `unlink()` để xóa các file binary, library, config.
* Sử dụng `rmdir()` để xóa các thư mục `/opt/myapp/bin`, `/opt/myapp/lib`, `/opt/myapp` và `/etc/myapp` (chỉ xóa nếu thư mục trống).



**2. Fix triệt để Compiler Warnings (-Wall -Wextra -std=gnu99):**

* Include đầy đủ các thư viện POSIX: `<sys/stat.h>`, `<sys/types.h>`, `<fcntl.h>`, `<unistd.h>`, `<stdio.h>`, `<stdlib.h>`, `<string.h>`, `<errno.h>`.
* Build Shared Library cần sử dụng cờ `-fPIC` và `-shared`. Binary ứng dụng cần link với `-L./build -lmy_lib` và cấu hình rpath (hoặc dặn người dùng set `LD_LIBRARY_PATH` qua file script sinh tự động).

**3. Security & Error Handling (Kiểm soát Quyền Hệ Thống):**

* **Check Root (Bắt buộc):** Các file cài vào `/opt/` và `/etc/` đòi hỏi quyền quản trị. Cả `setup.c` và `uninstall.c` PHẢI sử dụng hàm `geteuid()` ngay dòng đầu tiên của `main`. Nếu `geteuid() != 0`, in ra lỗi: *"Lỗi: Bạn phải chạy trình cài đặt bằng sudo (Root)!"* và `exit`.
* Bắt lỗi khi copy file: Nếu không tìm thấy file nguồn (do chưa compile), phải cảnh báo và dừng quá trình cài đặt (Rollback), không được để hệ thống sinh ra file rác bị lỗi độ dài 0 byte.

**4. Makefile & Báo cáo:**

* **Makefile:** * `make all`: Compile thư viện (`.so`), ứng dụng chính, `setup` và `uninstall`. Chứa tất cả vào thư mục `build/`.
* `make package`: Tạo ra một file nén `myapp-release.tar.gz` chứa thư mục `build/` và file `README.md` để phân phối (Mô phỏng bộ packet cho app).
* `make clean`: Dọn rác thư mục dev.


* **docs/README.md:** * Cung cấp Hướng dẫn sử dụng: Lệnh giải nén -> Lệnh chạy `./setup` (với sudo) -> Lệnh chạy app -> Lệnh `./uninstall`.
* Giải thích cơ chế cấp quyền (Permissions) trên Linux. Giải thích ý nghĩa của mode `0755` (rwxr-xr-x) cho thư mục/binary và `0644` (rw-r--r--) cho file config."



---

### Mẹo chuyên sâu cho bài này:

1. **Tuyệt đối không dùng hàm `system()`:** Nhiều bạn sinh viên khi viết tool cài đặt bằng C hay "lách luật" dùng lệnh `system("mkdir -p /opt/myapp")`. Điều này đi ngược lại mục đích học lập trình hệ thống. Prompt trên đã "khóa" chặt lối đi này, buộc AI phải dùng hàm `mkdir()`, `unlink()`, `chmod()` chuẩn của nhân Linux.
2. **Quản lý Shared Library (.so):** Khi cài thư viện `.so` vào `/opt/myapp/lib/`, hệ thống mặc định sẽ không biết tìm nó ở đâu (vì không nằm trong `/usr/lib/`). Nếu AI viết chuẩn, nó có thể sẽ thêm bước cập nhật `ldconfig` hoặc cấu hình biến môi trường `LD_LIBRARY_PATH` trong tài liệu `README.md`. Hãy để ý phần này khi lấy code về chạy thử nhé.