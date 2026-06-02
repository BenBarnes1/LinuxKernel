# Bài Tập: Multithread - Đọc 10 Files Ngẫu Nhiên

## Cấu Trúc Dự Án

```
bai2_tao10File5MSo/
├── src/                    # Mã nguồn C
│   ├── generate_files.c   # Tạo 10 files dữ liệu (5 triệu số mỗi file)
│   ├── single_thread.c    # Đọc tuần tự (Single Thread)
│   ├── multi_thread.c     # Đọc song song (Multi Thread)
│   └── unit_test.c        # Kiểm chứng kết quả
├── bin/                   # Thư mục chứa executable (được tạo sau khi build)
│   ├── generate_files
│   ├── single_thread
│   ├── multi_thread
│   └── unit_test
├── build/                 # Thư mục cho object files (nếu cần)
├── docs/                  # Tài liệu
│   └── BaoCaoLab.md      # Báo cáo chi tiết về bài tập
├── Makefile              # Build script
└── README.md             # File này
```

## Cách Sử Dụng Nhanh

### 1. Build Tất Cả
```bash
make all
```

### 2. Tạo Dữ Liệu (10 files, mỗi file 5 triệu số)
```bash
make generate
```

### 3. Chạy Unit Test Để Kiểm Chứng
```bash
make test
```

### 4. So Sánh Single Thread vs Multi Thread
```bash
make compare
```

### 5. Kiểm Tra Memory Leak với Valgrind
```bash
make valgrind-single
make valgrind-multi
```

## Các Lệnh Khác

| Lệnh | Mô Tả |
|------|-------|
| `make run-single` | Chạy Single Thread |
| `make run-multi` | Chạy Multi Thread |
| `make tsan-multi` | Thread Sanitizer (phát hiện race condition) |
| `make clean` | Xóa tất cả output |
| `make help` | Hiển thị trợ giúp |

## Chi Tiết Từng Module

### generate_files.c
- Tạo 10 files: `file_1.txt` đến `file_10.txt`
- Mỗi file chứa 5,000,000 số ngẫu nhiên (0-9)
- Mỗi số nằm trên một dòng riêng
- **Thời gian**: ~30-60 giây (tùy disk speed)

### single_thread.c
- Đọc tuần tự 10 files
- Tính tổng tất cả các số
- Đếm số lượng số lẻ
- **Output**: Thời gian thực thi

### multi_thread.c
- Tạo 10 threads, mỗi thread xử lý 1 file
- Các threads chạy song song
- **Output**: Thời gian thực thi + so sánh vs Single Thread

### unit_test.c
- Kiểm chứng dữ liệu files
- Xác nhận tổng số, tổng values, số lượng số lẻ
- **Output**: PASS/FAIL kết quả

## Xem Báo Cáo Chi Tiết

Mở [docs/BaoCaoLab.md](docs/BaoCaoLab.md) để xem:
- Luồng hoạt động chi tiết
- Giải thích vì sao Multithread nhanh/chậm hơn
- Cách chạy Valgrind
- Phân tích hiệu suất
- Troubleshooting

## Yêu Cầu Hệ Thống

- GCC compiler
- POSIX threads (pthread)
- Valgrind (optional, để kiểm tra memory leak)
- Linux OS

## Quick Start

```bash
# 1. Build
make all

# 2. Tạo data (lần đầu - mất khoảng 1 phút)
make generate

# 3. Kiểm chứng
make test

# 4. So sánh hiệu suất
make compare

# 5. Kiểm tra memory (optional)
make valgrind-single
make valgrind-multi

# 6. Dọn dẹp
make clean
```

---

**Tác giả**: Lab Lập Trình Hệ Thống  
**Ngày tạo**: 2026
