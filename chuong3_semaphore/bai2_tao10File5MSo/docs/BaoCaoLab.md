# Báo Cáo Lab: Multithread - Đọc 10 Files Ngẫu Nhiên

## 1. Giới Thiệu

Bài tập này so sánh hiệu suất xử lý giữa hai phương pháp:
- **Single Thread**: Đọc tuần tự 10 files
- **Multi Thread**: Mỗi luồng xử lý 1 file song song

Mục tiêu:
1. Hiểu rõ ưu nhược điểm của lập trình multithread
2. Kiểm tra lỗi kỹ lưỡng khi tạo luồng và xử lý file
3. Đo lường hiệu suất thực tế
4. Phát hiện và khắc phục rò rỉ bộ nhớ bằng Valgrind

## 2. Cấu Trúc Dự Án

```
bai2_tao10File5MSo/
├── generate_files.c     # Tạo 10 files dữ liệu
├── single_thread.c      # Đọc tuần tự
├── multi_thread.c       # Đọc song song
├── unit_test.c          # Kiểm chứng kết quả
├── Makefile             # Build script
└── BaoCaoLab.md         # Báo cáo này
```

## 3. Mô Tả Chi Tiết

### 3.1 generate_files.c - Tạo Dữ Liệu

**Chức năng**:
- Tạo 10 files (file_1.txt đến file_10.txt)
- Mỗi file chứa **5 triệu (5,000,000) số ngẫu nhiên** 1 chữ số (0-9)
- Mỗi số nằm trên một dòng riêng

**Kiểm tra lỗi**:
- ✓ Kiểm tra `fopen()` thất bại
- ✓ Kiểm tra `fclose()` thất bại
- ✓ In thông báo tiến độ

**Thời gian thực thi**: ~30-60 giây (tùy tốc độ disk)

### 3.2 single_thread.c - Đọc Tuần Tự

**Luồng hoạt động**:
```
Main Thread
    │
    ├─ Mở file_1.txt → Đọc 5M số → Tính tổng + đếm số lẻ
    ├─ Mở file_2.txt → Đọc 5M số → Tính tổng + đếm số lẻ
    ├─ ...
    └─ Mở file_10.txt → Đọc 5M số → Tính tổng + đếm số lẻ
```

**Kiểm tra lỗi**:
- ✓ Kiểm tra `fopen()` thất bại
- ✓ Kiểm tra `fclose()` thất bại
- ✓ Kiểm tra `fscanf()` thất bại

**Output**:
```
=== Chế độ Single Thread ===
Đang đọc tuần tự 10 files...

Đang xử lý file: file_1.txt ... Hoàn tất
Đang xử lý file: file_2.txt ... Hoàn tất
...
=== Kết quả Single Thread ===
Tổng cộng: 50000000 số
Tổng của các số: xxxxxx
Số lượng số lẻ: xxxxxx

Thời gian thực thi: x.xxxxxx giây
```

### 3.3 multi_thread.c - Đọc Song Song

**Luồng hoạt động**:
```
Main Thread
    │
    ├─ Tạo Thread 1 ┐
    ├─ Tạo Thread 2 │ (Song song)
    ├─ Tạo Thread 3 ├─ Mỗi thread xử lý 1 file
    ├─ ...          │
    └─ Tạo Thread 10┘
         │
         └─ pthread_join() - Chờ tất cả thread kết thúc
             │
             └─ Tính tổng kết quả từ tất cả threads
```

**Cấu trúc dữ liệu**:
```c
typedef struct {
    int file_id;           // ID của file (1-10)
    long long sum;         // Tổng các số trong file
    int odd_count;         // Số lượng số lẻ
    int total_numbers;     // Tổng số các số đọc được
    int error;             // Flag lỗi (1 = lỗi, 0 = OK)
} thread_data_t;
```

**Kiểm tra lỗi**:
- ✓ Kiểm tra `pthread_create()` thất bại
- ✓ Kiểm tra `pthread_join()` thất bại
- ✓ Kiểm tra lỗi bên trong thread (NULL pointer, mở file, đọc file)
- ✓ Sử dụng `strerror()` để in thông báo lỗi chi tiết
- ✓ Cleanup: Nếu thread nào tạo thất bại, join tất cả thread trước đó rồi exit

**Output**:
```
=== Chế độ Multi Thread ===
Đang tạo 10 luồng để xử lý 10 files...

Tạo luồng 1
Tạo luồng 2
...
Tạo luồng 10

Chờ tất cả luồng hoàn thành...

Luồng 1: Hoàn tất xử lý file_1.txt
Luồng 2: Hoàn tát xử lý file_2.txt
...
=== Kết quả Multi Thread ===
Tổng cộng: 50000000 số
Tổng của các số: xxxxxx
Số lượng số lẻ: xxxxxx

Thời gian thực thi: x.xxxxxx giây
```

### 3.4 unit_test.c - Kiểm Chứng Dữ Liệu

**Chức năng**:
- Tính toán "giá trị kỳ vọng" bằng cách đọc tất cả files lần nữa
- Kiểm chứng:
  - Tổng số = 50 triệu (10 files × 5M)
  - Tổng các số nằm trong [0, 450 triệu] (0 = tất cả 0, 450M = tất cả 9)
  - Số lẻ khoảng 50% ± 10% (5 số lẻ trong 10 số từ 0-9)

**Output**:
```
=== Unit Test - Kiểm chứng kết quả ===

Đang tính giá trị kỳ vọng từ tất cả files...

=== Giá trị kỳ vọng ===
Tổng số: 50000000
Tổng các số: xxxxxx
Số lượng số lẻ: xxxxxx

=== Kiểm chứng ===
✓ Tổng số files: 10
✓ Mỗi file có 5 triệu số
✓ Tổng cộng: 50000000 số
✓ Phạm vi số: 0-9 (single digit)
✓ Kỳ vọng tổng: xxxxxx
✓ Kỳ vọng số lẻ: xxxxxx (khoảng 50%)

=== Kiểm tra hợp lệ ===
✓ Tổng số khớp
✓ Tổng các số trong phạm vi hợp lệ [0, 450000000]
✓ Số lượng số lẻ hợp lý (25000000/50000000 = 50.00%)

=== Kết luận ===
✓ Tất cả kiểm chứng thành công!
```

## 4. Cách Sử Dụng

### 4.1 Build Các Chương Trình

```bash
# Build tất cả
make all

# Hoặc build riêng từng chương trình
make generate_files
make single_thread
make multi_thread
make unit_test
```

### 4.2 Tạo Dữ Liệu

```bash
make generate
# Hoặc
./generate_files
```

**Output**:
```
=== Bắt đầu tạo 10 files ===
Mỗi file chứa 5000000 số ngẫu nhiên (0-9)

Đang tạo file: file_1.txt ... Hoàn tất
Đang tạo file: file_2.txt ... Hoàn tất
...
Đang tạo file: file_10.txt ... Hoàn tất

=== Tạo xong tất cả 10 files ===
```

### 4.3 Chạy Unit Test

```bash
make test
# Hoặc
./unit_test
```

### 4.4 So Sánh Single Thread vs Multi Thread

```bash
# Chạy từng cái
make run-single
make run-multi

# Hoặc chạy cả hai để so sánh (với thời gian Unix time)
make compare
```

**Lưu ý**: Sử dụng `time` command để đo thời gian thực tế (user + system time)

### 4.5 Kiểm Tra Memory Leak

#### 4.5.1 Single Thread
```bash
make valgrind-single
```

**Lệnh đầy đủ**:
```bash
valgrind --leak-check=full --show-leak-kinds=all \
    --track-origins=yes --verbose \
    ./single_thread
```

#### 4.5.2 Multi Thread
```bash
make valgrind-multi
```

**Lệnh đầy đủ**:
```bash
valgrind --leak-check=full --show-leak-kinds=all \
    --track-origins=yes --verbose \
    --suppressions=/usr/share/valgrind/default.supp \
    ./multi_thread
```

**Ghi chú**:
- Flag `--suppressions`: Loại trừ các "lỗi giả" từ thread library
- Flag `--leak-check=full`: Kiểm tra toàn bộ memory allocation
- Flag `--show-leak-kinds=all`: Hiển thị tất cả loại leak
- Flag `--track-origins=yes`: Theo dõi nguồn gốc của uninitialized memory

#### 4.5.3 Thread Sanitizer (nếu hỗ trợ)
```bash
make tsan-multi
```

### 4.6 Dọn Dẹp

```bash
make clean
# Xóa: tất cả executable, .o files, file_*.txt, logs
```

## 5. Phân Tích Hiệu Suất

### 5.1 Single Thread vs Multi Thread

**Công thức tính toán**:
```
Total work = 10 files × 5,000,000 numbers = 50,000,000 số
```

**Single Thread**:
- Thời gian = Thời gian read file 1 + file 2 + ... + file 10
- CPU sử dụng = 100% (1 core)

**Multi Thread** (10 threads trên 10 cores):
- Thời gian ≈ Thời gian đọc 1 file (song song)
- CPU sử dụng = 100% × 10 cores (nếu đủ cores)

**Tỷ lệ tốc độ lý thuyết**:
$$\text{Speedup} = \frac{T_{single}}{T_{multi}} \approx \frac{10}{1} = 10 \times$$

### 5.2 Yếu Tố Ảnh Hưởng

| Yếu tố | Tác động |
|--------|---------|
| Số cores | ↑ cores → ↑ speedup |
| I/O disk | Nếu I/O là bottleneck, multithread hữu ích |
| Lock contention | Nếu có lock shared, multithread chậm hơn |
| Memory bandwidth | Nếu BW hạn chế, multithread không cải thiện |
| Context switching | Quá nhiều threads → overhead ↑ |

### 5.3 Khi Nào Multithread Hữu Ích

✓ **Nhanh hơn**:
- I/O operations nhiều (network, disk)
- Multiple cores có sẵn
- Ít lock contention

✗ **Chậm hơn hoặc không cải thiện**:
- Pure CPU-bound work (ít I/O)
- Single core system
- Mutex/lock contention cao

## 6. Kiểm Tra Lỗi - Code Quality

### 6.1 Error Handling

**Được kiểm tra trong code**:

1. **File Operations**:
   ```c
   fp = fopen(filename, "r");
   if (fp == NULL) {
       fprintf(stderr, "Lỗi: %s\n", strerror(errno));
       return -1;
   }
   
   if (fclose(fp) != 0) {
       fprintf(stderr, "Lỗi: %s\n", strerror(errno));
       return -1;
   }
   ```

2. **Thread Operations** (multi_thread.c):
   ```c
   result = pthread_create(&threads[i], NULL, thread_process_file, ...);
   if (result != 0) {
       fprintf(stderr, "Lỗi: %s\n", strerror(result));
       // Cleanup các thread đã tạo
       for (int j = 0; j < i; j++) {
           pthread_join(threads[j], NULL);
       }
       return -1;
   }
   ```

3. **Read Operations**:
   ```c
   while (fscanf(fp, "%d", &number) == 1) {
       // xử lý
   }
   
   if (ferror(fp)) {
       fprintf(stderr, "Lỗi khi đọc: %s\n", strerror(errno));
       return -1;
   }
   ```

### 6.2 Memory Management

**Multi Thread - Cấu trúc trong stack** (không cần malloc/free):
```c
thread_data_t thread_data[NUM_FILES];  // Stack allocation
// Không cần free, tự động giải phóng khi hàm kết thúc
```

**Ưu điểm**:
- ✓ Không bị memory leak
- ✓ Không fragmentation
- ✓ Nhanh hơn heap allocation

### 6.3 Compile Flags

```bash
-Wall -Wextra     # Enable all warnings
-std=c99           # C99 standard
-g                 # Debug symbols (cho Valgrind)
-lpthread          # Link pthread library
```

## 7. Chạy Valgrind - Hướng Dẫn Chi Tiết

### 7.1 Chuẩn Bị

```bash
# Cài đặt Valgrind (nếu chưa có)
sudo apt-get install valgrind

# Build với debug symbols
make all
```

### 7.2 Chạy Valgrind cho Single Thread

```bash
valgrind --leak-check=full --show-leak-kinds=all \
    --track-origins=yes --verbose \
    ./single_thread > valgrind_single.log 2>&1
```

**Output mong đợi**:
```
==12345== HEAP SUMMARY:
==12345==     in use at exit: 0 bytes in 0 blocks
==12345==   total heap alloc+freed: X bytes in Y blocks
==12345==   total malloc'd+freed: X bytes in Y blocks
==12345==   total small allocs+freed: X bytes in Y blocks
==12345== 
==12345== All heap blocks were freed -- no leaks are possible
==12345== For counts of detected and suppressed errors, rerun with: -v
```

### 7.3 Chạy Valgrind cho Multi Thread

```bash
valgrind --leak-check=full --show-leak-kinds=all \
    --track-origins=yes --verbose \
    --suppressions=/usr/share/valgrind/default.supp \
    ./multi_thread > valgrind_multi.log 2>&1
```

**Giải thích flag**:
- `--leak-check=full`: Kiểm tra toàn bộ indirect leaks
- `--show-leak-kinds=all`: Hiển thị tất cả loại (definite, indirect, possible, reachable)
- `--track-origins=yes`: Ghi lại nơi mà memory được allocate
- `--suppressions`: Loại trừ warnings từ system libraries

### 7.4 Phân Tích Output Valgrind

**Các loại leak**:

1. **Definite leak** (xấu):
   ```
   ==123== 100 bytes in 5 blocks are definitely lost in loss record N of M
   ```
   → Cần fix ngay

2. **Possible leak** (cảnh báo):
   ```
   ==123== 50 bytes in 1 blocks are possibly lost
   ```
   → Kiểm tra xem có thực sự leak không

3. **Reachable** (có thể ignore):
   ```
   ==123== 10 bytes in 1 blocks are still reachable
   ```
   → Program không free nhưng vẫn có reference

4. **Suppressed** (loại trừ):
   ```
   ==123== 0 bytes in 0 blocks are suppressed
   ```
   → Được loại trừ bởi suppressions file

## 8. Kết Quả Dự Kiến

### 8.1 Dữ Liệu

```
Total: 50 triệu số
Tổng: ~225 triệu (25 triệu × 9)
Số lẻ: ~25 triệu (50%)
```

### 8.2 Thời Gian Thực Thi

**Ước tính** (SSD, multi-core):

| Chế độ | Thời gian |
|-------|----------|
| Single Thread | 5-10 giây |
| Multi Thread (10 cores) | 1-3 giây |
| Speedup | 2-5× |

**Ghi chú**: Tùy thuộc vào:
- Tốc độ disk
- Số CPU cores
- Tài nguyên hệ thống khác

### 8.3 Valgrind

**Kết quả mong đợi**:
```
All heap blocks were freed -- no leaks are possible
ERROR SUMMARY: 0 errors from 0 contexts (suppressed: N from M)
```

## 9. Troubleshooting

### 9.1 Vấn đề Phổ Biến

| Vấn đề | Nguyên nhân | Giải pháp |
|-------|-----------|---------|
| "pthread_create: No such file" | Thiếu `-lpthread` | Thêm flag vào Makefile |
| Valgrind báo leak | Memory không được free | Kiểm tra `malloc/free` pairs |
| Multi thread chậm hơn | Single-threaded overhead | Có thể do I/O bottleneck |
| Segmentation fault | Buffer overflow hoặc NULL pointer | Dùng Valgrind để debug |

### 9.2 Debug Multi Thread

**Chạy với gdb**:
```bash
gdb ./multi_thread
(gdb) run
(gdb) bt  # backtrace
(gdb) info threads
(gdb) thread 1  # chuyển đến thread 1
```

**Thread Sanitizer** (bắt race conditions):
```bash
gcc -g -O1 -fsanitize=thread multi_thread.c -lpthread -o multi_thread_tsan
./multi_thread_tsan
```

## 10. Kết Luận

Bài tập này minh họa:

1. ✓ **Multithread cơ bản**: pthread_create, pthread_join
2. ✓ **Error handling**: Kiểm tra lỗi kỹ lưỡng
3. ✓ **Memory management**: Tránh memory leak
4. ✓ **Performance**: So sánh single vs multi thread
5. ✓ **Testing**: Unit test + Valgrind
6. ✓ **Code quality**: Clean code, proper error messages

**Học được**:
- Khi nào dùng multithread
- Cách kiểm chứng kết quả
- Phát hiện memory leak
- Đo lường hiệu suất thực tế

---

**Tác giả**: Lab Lập Trình Hệ Thống  
**Ngày**: 2026  
**License**: MIT
