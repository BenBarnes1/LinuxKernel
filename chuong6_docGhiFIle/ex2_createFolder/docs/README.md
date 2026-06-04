# HƯỚNG DẪN ĐÓNG GÓI VÀ TRIỂN KHAI ỨNG DỤNG C TRÊN LINUX

## 1. Giới thiệu
Dự án này mô phỏng lại cách các trình quản lý gói (như APT, DPKG) cài đặt phần mềm vào hệ thống Linux. Nó sử dụng hoàn toàn các **System Call cấp thấp** (`open`, `read`, `write`, `mkdir`, `chmod`) để copy dữ liệu và thiết lập quyền, tuyệt đối không dùng lệnh Bash `system()`.

## 2. Cấu trúc sau khi cài đặt (FHS - Filesystem Hierarchy Standard)
Theo chuẩn Linux, ứng dụng cài từ mã nguồn thường nằm ở `/opt/` hoặc `/usr/local/`.
* **Binary:** `/opt/myapp/bin/main_app` (Phân quyền 0755 - rwxr-xr-x)
* **Thư viện (.so):** `/opt/myapp/lib/libmy_lib.so` (Phân quyền 0755)
* **Cấu hình:** `/etc/myapp/app.conf` (Phân quyền 0644 - rw-r--r--)

## 3. Hướng dẫn Sử dụng (Step-by-step)

**Bước 1: Biên dịch và đóng gói**
Chạy lệnh tại thư mục gốc:
`make all`
`make package`
Lệnh này sẽ sinh ra file nén `myapp-release.tar.gz`. Đây chính là "bộ packet" để gửi cho khách hàng.

**Bước 2: Cài đặt (Setup)**
Do ứng dụng can thiệp vào `/opt/` và `/etc/`, bạn BẮT BUỘC phải dùng quyền root.
`sudo ./build/setup`

**Bước 3: Chạy ứng dụng**
Sau khi cài đặt, chạy ứng dụng bằng đường dẫn tuyệt đối:
`/opt/myapp/bin/main_app`

**Bước 4: Gỡ cài đặt (Uninstall)**
Để dọn dẹp sạch sẽ máy tính:
`sudo ./build/uninstall`

**Bước 5: Kiểm tra tự động**
Để test xem cài đặt đã chuẩn vị trí chưa:
`make test`

## 4. Giải thích thủ thuật Makefile (rpath)
Trong `Makefile`, file binary được compile kèm cờ `-Wl,-rpath=/opt/myapp/lib`. Cờ này "nhúng" cứng đường dẫn tìm kiếm thư viện vào file thực thi. Nhờ đó, khi người dùng chạy app ở `/opt/`, hệ điều hành sẽ tự động biết tìm file `.so` ở đâu mà không bị báo lỗi "shared object file: No such file or directory".
