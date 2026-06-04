"Tôi đang làm bài Lab Lập trình C trên Linux về thao tác File System và Cơ chế Phân quyền (File Permissions). Hãy viết một chương trình C thực hiện 2 nhiệm vụ:

Tự động tạo ra một cây thư mục cấu trúc như sau:

Thư mục gốc: Test folder (Quyền: rw-rw-r--)

Bên trong Test folder có: Thư mục Test1 (Quyền: rw-rw-r--) và File efg (Quyền: rw-rw-r--).

Bên trong Test1 có: File abc (Quyền: r--r--r-- / Read-only).

Viết một hàm duyệt cây thư mục vừa tạo, kiểm tra mode của từng file/thư mục và chỉ in ra màn hình những file có mode là Read-only (Chỉ đọc, không có quyền ghi ở cả User, Group và Other).

Yêu cầu Kiến trúc & Thư mục:
Tổ chức dự án theo chuẩn:

src/fs_builder.h & src/fs_builder.c: Chứa các hàm create_tree() dùng để tạo thư mục, tạo file và set quyền.

src/fs_scanner.h & src/fs_scanner.c: Chứa hàm find_readonly_files() dùng opendir/readdir và stat để duyệt đệ quy (recursive) và lọc quyền.

src/main.c: Hàm main kết nối 2 module trên.

tests/test_permissions.c: File Unit Test để kiểm tra hàm check quyền Read-only có hoạt động đúng với các biến mode_t giả lập không.

bin/, docs/BaoCao_FileMode.md, Makefile.

1. Core Logic (Xử lý Bẫy Phân quyền & Umask):

Bẫy thư mục: Đề bài yêu cầu thư mục Test folder và Test1 có quyền rw-rw-r-- (0664). Nhưng ở Linux, nếu thư mục mất quyền Execute (x), ta không thể tạo file bên trong nó. Giải pháp bắt buộc: Hàm create_tree() phải tạo thư mục với quyền 0775 (hoặc 0700) để có thể chui vào tạo file efg và abc. Sau khi tạo xong toàn bộ file con, mới dùng chmod() để giáng quyền của thư mục xuống 0664 đúng như yêu cầu.

Xử lý umask: Gọi umask(0) ở đầu chương trình để HĐH không tự động trừ bớt quyền khi gọi mkdir() hoặc open().

Tạo File: Sử dụng open(path, O_CREAT | O_WRONLY, mode) hoặc creat(). File efg mode 0664, file abc mode 0444.

Lọc Read-only: Dùng stat(). Một file được coi là Read-only nếu KHÔNG có cờ Write ở bất kỳ nhóm nào. Logic kiểm tra: !(mode & S_IWUSR) && !(mode & S_IWGRP) && !(mode & S_IWOTH). Phải loại trừ thư mục . và ...

2. Fix triệt để Compiler Warnings (-Wall -Wextra -std=gnu99):

Include đầy đủ <sys/stat.h>, <sys/types.h>, <fcntl.h>, <dirent.h>, <unistd.h>, <stdio.h>, <stdlib.h>, <string.h>.

Cẩn thận khi duyệt đệ quy, phải ghép chuỗi đường dẫn (Path) đàng hoàng bằng snprintf() trước khi ném vào stat().

3. Security & Error Handling (Bắt lỗi):

Nếu chạy lại chương trình lần 2, hàm mkdir có thể báo lỗi "File exists", cần bắt lỗi này một cách duyên dáng.

Đặc biệt: Khi duyệt lại thư mục đã bị set quyền 0664, hàm opendir() sẽ thất bại (Permission denied). Hãy cấp lại quyền 0700 cho thư mục trước khi bắt đầu hàm find_readonly_files(), và in ra cảnh báo cho người dùng hiểu.

4. Makefile & Báo cáo:

Makefile: make all (build ra bin/fs_app), make test, make clean. Lệnh clean cần cẩn thận vì thư mục không có quyền x sẽ không thể rm -rf bình thường được, phải chmod +x trước khi xóa.

docs/BaoCao_FileMode.md: * Giải thích rõ về ý nghĩa các bit rwx.

Trình bày chi tiết về cái bẫy "Quyền Execute trên thư mục" và cách code C đã lách qua nó như thế nào (tạo xong file mới khóa thư mục lại).

Giải thích công dụng của hàm umask(0)."


Mẹo nhỏ cho bài Lab này:
Vì code AI sinh ra sẽ động chạm đến việc khóa quyền thư mục (set về 0664), sau khi bạn chạy chương trình xong, bạn ra ngoài Terminal gõ ls -l hoặc click đúp vào thư mục Test folder sẽ thấy hệ điều hành báo Permission Denied (không cho vào xem).

Đây là hiện tượng hoàn toàn bình thường và chứng tỏ code đã chạy đúng 100% yêu cầu hình vẽ. Nếu muốn xóa thư mục đó đi để test lại, bạn phải gõ lệnh:

Bash
chmod -R 777 "Test folder"
rm -rf "Test folder"