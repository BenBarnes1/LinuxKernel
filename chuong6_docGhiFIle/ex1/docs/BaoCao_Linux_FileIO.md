# BÁO CÁO LAB: GIAO TIẾP VÀ QUẢN LÝ FILE TRÊN LINUX (USER-SPACE & KERNEL-SPACE)

## 1. Triết lý "Everything is a file" (Mọi thứ đều là file)
Điểm cốt lõi của bài Lab này là minh họa triết lý thiết kế vĩ đại nhất của Linux/Unix. Hệ điều hành cung cấp chung một bộ giao diện lập trình (System Calls) bao gồm `open()`, `read()`, `write()`, và `close()` để thao tác với mọi thứ:
* **Bài 1:** Dùng `open/read/write` cho một file text thông thường trên ổ cứng (Regular File).
* **Bài 2:** Thư mục cũng là file. Dù ta dùng `opendir/readdir` để tiện lợi, nhưng bản chất Linux vẫn coi thư mục là một file đặc biệt chứa một bảng danh sách (Tên file con + Inode).
* **Bài 3:** Thiết bị ngoại vi (Device/Driver) cũng là file. Ta dùng đúng hàm `open` và `write` để đẩy lệnh xuống Kernel thông qua file `/dev/misc-module`. Không cần các hàm kết nối phần cứng phức tạp.

## 2. Chi tiết thực thi (Execution Details)

### 2.1. Bài 1 - Regular File và lseek()
* **Mục đích:** Xử lý file cấp thấp (Không dùng `fopen` của C chuẩn mà dùng `open` của POSIX).
* **Giải thích `lseek()`:** Hàm này thay đổi vị trí của con trỏ (File Offset) bên trong bảng mô tả file (File Descriptor Table) của Kernel. Việc dịch offset = 11 bằng `SEEK_SET` giúp ta nhảy cóc trực tiếp đến dữ liệu cần thiết mà không phải đọc toàn bộ file vào RAM.

### 2.2. Bài 2 - Directory và Metadata
* **Lỗi kinh điển cần tránh:** Hàm `readdir()` chỉ trả về cấu trúc `dirent` (chứa tên file `d_name`). Nếu ta ném thẳng `d_name` vào hàm `stat()` để lấy kích thước file, hàm sẽ lỗi "No such file". Bởi vì `stat()` sẽ tìm file đó ở thư mục hiện hành, chứ không phải thư mục ta đang duyệt.
* **Cách fix:** Bắt buộc dùng `snprintf()` ghép `TARGET_DIR` + `/` + `d_name` để tạo thành đường dẫn tuyệt đối trước khi gọi `stat()`.

### 2.3. Bài 3 - Giao tiếp Kernel qua Character Device
* Character Device (Thiết bị ký tự) là giao diện giúp User truyền từng byte dữ liệu (stream) xuống Driver.
* Hàm `write()` ở User-space sẽ kích hoạt hàm `misc_write()` bên trong mã nguồn Kernel C. Tương tự, `read()` ở User-space sẽ gọi `misc_read()` lấy dữ liệu từ Kernel bằng hàm bảo mật `copy_to_user()`.

## 3. Hướng dẫn Build và Load Driver (Step-by-step)

Để chạy được Bài 3, làm đúng theo các bước sau:

**Bước 1: Biên dịch Driver (Kernel Space)**
Mở terminal tại thư mục gốc của project, gõ:
```bash
cd module
make
**Bước 2: Nạp Driver vào Kernel**

Bash
sudo insmod misc-module.ko
Kiểm tra xem hệ thống đã ghi nhận chưa bằng lệnh: dmesg | tail hoặc lsmod | grep misc_module.

Bước 3: Phân quyền cho Device File
Mặc định /dev/misc-module chỉ có quyền root. Để User bình thường (ex3_driver_test.c) truy cập được, ta phải cấp quyền:

Bash
sudo chmod 666 /dev/misc-module
Bước 4: Test bằng User App
Quay lại thư mục gốc, gõ:

Bash
make
./bin/ex3_driver_test
Bước 5: Gỡ bỏ Driver (Dọn dẹp)
Khi không test nữa, phải tháo module ra khỏi Kernel:

Bash
sudo rmmod misc_module