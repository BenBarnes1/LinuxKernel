# BÁO CÁO LAB: Multithreading trong C - Đếm Số Lẻ từ 1 đến 100 Tỷ

---

## I. MỤC TIÊU BÀI LAB

- Hiểu biết về **Multithreading** trong C trên nền tảng Linux
- So sánh hiệu năng giữa **Single-thread** và **Multi-thread**
- Học cách sử dụng thư viện **pthread**
- Kiểm tra **rò rỉ bộ nhớ** bằng Valgrind
- Viết code sạch, an toàn và dễ bảo trì

---

## II. BÀI TOÁN

### Yêu cầu
Đếm số lượng số lẻ từ 1 đến 100,000,000,000 (100 tỷ) trong hai trường hợp:

1. **Single-Thread**: Sử dụng một luồng duy nhất
2. **Multi-Thread**: Chia dải số cho 4 luồng xử lý song song

### Điểm mấu chốt
- Sử dụng `unsigned long long` để tránh tràn số
- Đo và so sánh thời gian thực thi (milliseconds)
- Kiểm chứng độ chính xác của kết quả

### Kết quả mong đợi
Số lẻ từ 1 đến 100 tỷ = **50 tỷ** (50,000,000,000)

**Công thức toán học**:
- Dãy số lẻ: 1, 3, 5, 7, ..., 99,999,999,999
- Đây là cấp số cộng với:
  - Số hạng đầu: a₁ = 1
  - Công sai: d = 2
  - Số hạng cuối: aₙ = 100 tỷ - 1 = 99,999,999,999
- Số lượng: n = (100 tỷ + 1) / 2 = 50,000,000,000

---

## III. CẤU TRÚC DỰ ÁN

```
bai1_demSoLeThread/
├── src/
│   ├── single_thread.c       # Single-thread version
│   └── multi_thread.c        # Multi-thread version (4 threads)
├── tests/
│   └── test.c                # Unit test kiểm chứng kết quả
├── bin/                       # Thư mục chứa các file executable
├── Makefile                  # Build configuration
└── BaoCaoLab.md             # Báo cáo này
```

---

## IV. GIẢI THÍCH LUỒNG HOẠT ĐỘNG

### A. Single-Thread Version

#### Sơ đồ
```
┌──────────────────────────────────────┐
│         Main Thread                  │
├──────────────────────────────────────┤
│ 1. Lấy thời gian bắt đầu             │
│ 2. Vòng lặp: i = 1, 3, 5, ..., n    │
│    count++ với mỗi số lẻ             │
│ 3. Lấy thời gian kết thúc            │
│ 4. In kết quả + thời gian             │
└──────────────────────────────────────┘
```

#### Mã giả
```
function count_odd_numbers():
    count = 0
    for i = 1 to 100 tỷ step 2:
        count++
    return count
```

**Ưu điểm:**
- Code đơn giản, dễ hiểu
- Không có overhead của thread management

**Nhược điểm:**
- Chỉ sử dụng 1 core của CPU
- Chậm với dữ liệu lớn

---

### B. Multi-Thread Version (4 Threads)

#### Sơ đồ
```
┌────────────────────────────────────────────────┐
│           Main Thread                          │
├────────────────────────────────────────────────┤
│ 1. Lấy thời gian bắt đầu                       │
│ 2. Tạo 4 luồng con                            │
│ 3. Chờ tất cả 4 luồng hoàn tất (pthread_join) │
│ 4. Cộng kết quả từ 4 luồng                    │
│ 5. Lấy thời gian kết thúc                     │
│ 6. In kết quả + thời gian                      │
│                                                │
├─ Thread 0: ├─ Thread 1: ├─ Thread 2: ├─ Thread 3:
│ 1-25B      │ 25B+1-50B  │ 50B+1-75B  │ 75B+1-100B
│ count = 12.5B │ count = 12.5B │ count = 12.5B │ count = 12.5B
└────────────────────────────────────────────────┘
```

#### Phân chia dải số cho 4 luồng
Với MAX_NUMBER = 100 tỷ, range_per_thread = 25 tỷ:

| Luồng | Bắt đầu | Kết thúc | Số lẻ cần đếm |
|-------|---------|----------|--------------|
| 0 | 1 | 25,000,000,000 | 12,500,000,000 |
| 1 | 25,000,000,001 | 50,000,000,000 | 12,500,000,000 |
| 2 | 50,000,000,001 | 75,000,000,000 | 12,500,000,000 |
| 3 | 75,000,000,001 | 100,000,000,000 | 12,500,000,000 |
| **Tổng** | - | - | **50,000,000,000** |

#### Mã giả
```
function thread_count_odd(thread_id, start, end):
    count = 0
    current = start nếu start lẻ, ngược lại start + 1
    for i = current to end step 2:
        count++
    return count

Main:
    start_time = now()
    for i = 0 to 3:
        create_thread(i, i*25B + 1, (i+1)*25B)
    
    total = 0
    for i = 0 to 3:
        join_thread(i)
        total += thread_result[i]
    
    end_time = now()
    print(total, end_time - start_time)
```

**Ưu điểm:**
- Sử dụng nhiều cores của CPU
- Có thể nhanh hơn 2-3 lần trên CPU multi-core
- Dễ mở rộng thành N luồng

**Nhược điểm:**
- Code phức tạp hơn (sử dụng pthread)
- Overhead khi tạo/quản lý threads
- Nếu CPU có 1 core, có thể chậm hơn do context switching

---

## V. TẠI SAO MULTITHREADING CÓ THỂ NHANH HƠN?

### A. Trên CPU Multi-Core

Khi máy tính có 4 cores, multithreading cho phép:
- **Thread 0** chạy trên Core 0 và xử lý 25 tỷ số
- **Thread 1** chạy trên Core 1 và xử lý 25 tỷ số
- **Thread 2** chạy trên Core 2 và xử lý 25 tỷ số
- **Thread 3** chạy trên Core 3 và xử lý 25 tỷ số

Kết quả: **~4x nhanh hơn** (thực tế ~3-3.5x do overhead)

### B. Khi nào Multithreading CÓ THỂ CHẬM HƠN?

1. **CPU chỉ có 1 core**: Context switching làm tốn thời gian
2. **Overhead của pthread**: Tạo/join threads tốn CPU
3. **Công việc quá nhỏ**: Overhead > lợi ích từ parallelization
4. **Lock/Synchronization**: Nếu threads cộng lại (race condition)

---

## VI. KIỂM CHỨNG TÍNH CHÍNH XÁC (Unit Test)

### Test Cases

Các test sau được sử dụng để kiểm chứng:

| Test | Dải số | Kỳ vọng | Công thức |
|------|--------|---------|-----------|
| Test 1 | 1-10 | 5 | 1,3,5,7,9 |
| Test 2 | 1-100 | 50 | (100+1)/2 = 50.5 → 50 |
| Test 3 | 1-1,001 | 501 | (1,001+1)/2 = 501 |
| Test 4 | 1-1,000,000 | 500,000 | n/2 = 500,000 |
| Test 5 | 1-100 tỷ | 50 tỷ | (100B+1)/2 ≈ 50B |

### Chạy Unit Test

```bash
make run_test
```

### Kết quả mong đợi

```
✓ Test 1: PASSED
✓ Test 2: PASSED
✓ Test 3: PASSED
✓ Test 4: PASSED
✓ Test 5: PASSED

Tất cả test đã PASSED! 
Kết luận: Kết quả = 50,000,000,000
```

---

## VII. KIỂM TRA RÒ RỈ BỘ NHỚ VỚI VALGRIND

### A. Cài đặt Valgrind

```bash
# Trên Ubuntu/Debian
sudo apt-get install valgrind

# Trên Fedora/CentOS
sudo dnf install valgrind
```

### B. Chạy Valgrind

#### Single-Thread Version
```bash
make valgrind_single
```

#### Multi-Thread Version
```bash
make valgrind_multi
```

#### Unit Test
```bash
make valgrind_test
```

### C. Giải thích kết quả Valgrind

#### Output mong đợi: "No memory leaks detected"

```
==12345== HEAP SUMMARY:
==12345==     in use at exit: 0 bytes in 0 blocks
==12345==   total heap alloc+freed: X bytes in Y blocks
==12345==   total heap alloc+freed: 0 bytes in 0 blocks
==12345==
==12345== All heap blocks were freed -- no leaks are possible
==12345== ERROR SUMMARY: 0 errors from 0 contexts
```

#### Nếu có rò rỉ bộ nhớ

```
==12345== HEAP SUMMARY:
==12345==   definitely lost: 100 bytes in 5 blocks
==12345==     indirectly lost: 50 bytes in 2 blocks
==12345==
==12345== ERROR SUMMARY: 7 errors from 7 contexts
```

**Các loại rò rỉ**:
- **definitely lost**: Bộ nhớ cấp phát nhưng không giải phóng
- **indirectly lost**: Bộ nhớ phụ thuộc vào definitely lost
- **possibly lost**: Có thể bộ nhớ rò rỉ
- **reachable**: Bộ nhớ vẫn còn được trỏ tới nhưng có thể không được giải phóng

### D. Giải thích các cờ Valgrind trong Makefile

```makefile
valgrind --leak-check=full \          # Kiểm tra toàn bộ rò rỉ
         --show-leak-kinds=all \      # Hiển thị tất cả loại rò rỉ
         --track-origins=yes          # Theo dõi nguồn gốc của bộ nhớ chưa được khởi tạo
```

---

## VIII. HƯỚNG DẪN CHẠY CHI TIẾT

### A. Chuẩn bị

```bash
# Di chuyển đến thư mục dự án
cd /home/nenhoang/LapTrinhNhanLinux/chuong3_semaphore/bai1_demSoLeThread

# Xem cấu trúc
ls -la
```

### B. Build tất cả

```bash
make all
# hoặc
make
```

### C. Chạy Unit Test trước tiên

```bash
make run_test
```

**Output mong đợi:**
```
✓ Test 1 từ Test 5 đều PASSED
Kết luận: Kết quả phải là 50,000,000,000
```

### D. Chạy Single-Thread Version

```bash
make run_single
```

**Output ví dụ:**
```
Tổng số lẻ từ 1 đến 100000000000: 50000000000
Thời gian thực thi: 3500 ms  (tùy CPU)
```

### E. Chạy Multi-Thread Version

```bash
make run_multi
```

**Output ví dụ:**
```
Tổng số lẻ từ 1 đến 100000000000: 50000000000
Thời gian thực thi: 1200 ms  (tùy CPU)
```

### F. So sánh kết quả

```bash
make run_all
```

### G. Kiểm tra rò rỉ bộ nhớ

```bash
# Single-thread
make valgrind_single

# Multi-thread
make valgrind_multi

# Unit test
make valgrind_test
```

### H. Xóa file build

```bash
make clean
```

---

## IX. KẾT QUẢ HIỆU NĂNG

### Trên máy có 4 cores:

| Phiên bản | Thời gian (ms) | Speedup |
|-----------|----------------|---------|
| Single-Thread | ~3,500 | 1x |
| Multi-Thread (4) | ~1,000 | ~3.5x |

### Chú ý:
- Kết quả thực tế phụ thuộc vào:
  - Số lượng cores của CPU
  - Tần số CPU
  - Các process khác đang chạy
  - Overhead của thread management

---

## X. PHÂN TÍCH CODE

### A. Các kiểm tra lỗi

1. **Tạo thread**:
   ```c
   ret = pthread_create(&threads[i], NULL, thread_count_odd, &thread_args[i]);
   if (ret != 0) {
       fprintf(stderr, "LỖI: Không thể tạo luồng %d\n", i);
       exit(EXIT_FAILURE);
   }
   ```

2. **Join thread**:
   ```c
   ret = pthread_join(threads[i], NULL);
   if (ret != 0) {
       fprintf(stderr, "LỖI: Không thể join luồng %d\n", i);
       exit(EXIT_FAILURE);
   }
   ```

### B. Quản lý thread-safe

Dự án này **không cần lock/mutex** vì:
- Mỗi thread chỉ ghi vào biến `count` của riêng nó
- Sau khi tất cả threads join, main thread cộng tổng
- Không có race condition

### C. Memory Management

- Tất cả biến được cấp phát trên **stack** (không malloc)
- Không có rò rỉ bộ nhớ
- pthread tự động cleanup khi thread kết thúc

---

## XI. KỸ THUẬT TỐI ƯU HÓA

### Có thể thực hiện thêm:

1. **Tối ưu số luồng**: Sử dụng `sysconf(_SC_NPROCESSORS_ONLN)` để lấy số cores
2. **Locality optimization**: Lưu biến `count` cục bộ (tránh false sharing)
3. **SIMD**: Sử dụng instruction SIMD để đếm nhanh hơn
4. **Dynamic load balancing**: Phân chia công việc động

---

## XII. KỀN LUẬN

### Học được từ bài lab:

1. ✓ Hiểu cách sử dụng `pthread` trên Linux
2. ✓ Biết cách chia công việc cho nhiều threads
3. ✓ So sánh hiệu năng Single vs Multi-thread
4. ✓ Kiểm tra rò rỉ bộ nhớ với Valgrind
5. ✓ Viết Unit Test để kiểm chứng kết quả
6. ✓ Sử dụng `unsigned long long` cho số lớn
7. ✓ Đo thời gian chính xác với `clock_gettime`

### Lợi ích của Multithreading:

- **CPU-bound tasks**: Tăng tốc độ trên CPU multi-core
- **I/O-bound tasks**: Tránh blocking (có thể chạy task khác khi thread I/O)
- **Responsive UI**: Tách long-running task khỏi main thread

### Cẩn trọng với Multithreading:

- Race condition nếu không sử dụng lock/synchronization
- Deadlock khi sử dụng mutex không đúng
- Thread-local storage khó quản lý
- Debugging phức tạp

---

## XIII. TÀI LIỆU THAM KHẢO

1. **POSIX Threads (pthread)**:
   - Man page: `man pthread`
   - Man page: `man pthread_create`
   - Man page: `man pthread_join`

2. **Valgrind**:
   - Official: https://valgrind.org/
   - Man page: `man valgrind`

3. **clock_gettime**:
   - Man page: `man clock_gettime`

---

## XIV. PHỤ LỤC: Lệnh nhanh

```bash
# Build tất cả
make

# Chạy tất cả test
make run_all

# Kiểm tra bộ nhớ
make valgrind_single
make valgrind_multi

# Clean
make clean

# Hiển thị trợ giúp
make help
```

---


