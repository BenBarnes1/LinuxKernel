# BÁO CÁO LAB: CẤU TRÚC THƯ MỤC VÀ BẪY PHÂN QUYỀN TRÊN LINUX

## 1. Giải mã Quyền truy cập (File Permissions)
Trên Linux, quyền truy cập được biểu diễn bằng hệ cơ số 8 (Octal) gồm 3 chữ số tương ứng với: **User (Chủ sở hữu) - Group (Nhóm) - Other (Người khác)**.
Mỗi chữ số được tổng hợp từ 3 bit:
* `r` (Read) = 4
* `w` (Write) = 2
* `x` (Execute) = 1

Ví dụ từ đề bài:
* `rw-rw-r--`: (4+2)-(4+2)-(4) = `0664`
* `r--r--r--`: (4)-(4)-(4) = `0444`

## 2. Cái bẫy "Quyền Execute trên Thư Mục"
* **Với File thường:** Quyền `x` (Execute) cho phép chạy file đó như một chương trình.
* **Với Thư mục:** Quyền `x` có nghĩa là **Traverse (Đi xuyên qua)**. Nếu thư mục KHÔNG có quyền `x`, bạn không thể `cd` vào trong, không thể dùng `ls -l` để xem thông tin file con, và **tuyệt đối không thể tạo file bên trong nó**.
* **Giải pháp trong Code:** Hàm `create_tree()` đã "lách luật" bằng cách ban đầu tạo thư mục với quyền `0775` (Có `x`). Sau khi tạo xong toàn bộ `Test1`, `efg` và `abc` nằm ngoan ngoãn bên trong, chương trình mới dùng hàm `chmod()` để giáng quyền các thư mục này về `0664` đúng như hình vẽ.

## 3. Vai trò của umask(0)
Mặc định Linux có cơ chế `umask` (thường là 0022 hoặc 0002) nhằm tự động trừ bớt quyền khi user tạo file mới để đảm bảo an toàn. 
Ví dụ: Lệnh `mkdir("dir", 0664)` sẽ bị HĐH ngầm hiểu là `0664 & ~0022 = 0644`. 
Để code C thiết lập chính xác 100% quyền yêu cầu, ta phải gọi `umask(0)` ở ngay đầu chương trình để triệt tiêu cơ chế bảo vệ ngầm này.
