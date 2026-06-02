# 🔒 Mutex với Biến dùng chung - Thread Synchronization Lab

**Môn học:** Lập Trình C trên Linux - Đồng bộ hóa Đa luồng  
**Chủ đề:** Thread Synchronization bằng Mutex  
**Trạng thái:** ✅ Hoàn thành

---

## 📝 Mô Tả Bài Toán

### Bài Toán 1: Mutex với Biến dùng chung (Shared Variable)

**Yêu cầu:**
- Tạo một biến toàn cục `counter` ban đầu bằng 0
- Tạo 2 thread
- Mỗi thread sử dụng vòng lặp để tăng `counter` lên 1 đơn vị
- Mỗi thread tăng `counter` **1 triệu lần**
- **Bắt buộc** sử dụng `pthread_mutex_t` để lock/unlock và tránh Race Condition
- In ra kết quả cuối cùng của `counter`

**Kết quả kỳ vọng:**
```
counter = 2,000,000
(2 thread × 1,000,000 lần = 2,000,000)
```

---

## 📁 Cấu Trúc Thư Mục

```
bai3_mutexTangBien/
├── src/
│   ├── bai1_mutex_main.c         # Chương trình chính (Bài 1)
│   └── bai1_mutex_test.c         # Unit Test
├── bin/
│   ├── bai1_mutex                # Thực thi chương trình chính
│   └── bai1_mutex_test           # Thực thi unit test
├── include/                       # Chứa header files (nếu cần)
├── Makefile                      # Build file
├── BaoCao_Mutex.md               # Báo cáo chi tiết
└── README.md                     # Hướng dẫn sử dụng (file này)
```

### Giải Thích Các File

| File | Mục Đích | Ghi Chú |
|------|----------|--------|
| **src/bai1_mutex_main.c** | Chương trình chính | Tạo 2 thread, tăng counter an toàn với mutex |
| **src/bai1_mutex_test.c** | Unit Test | Kiểm tra kết quả với 10k, 100k, 1M lần lặp |
| **bin/** | Thư mục output | Chứa các file thực thi sau khi biên dịch |
| **include/** | Header files | Để sử dụng khi project phức tạp hơn |
| **Makefile** | Build automation | Hỗ trợ valgrind, helgrind, clean |
| **BaoCao_Mutex.md** | Báo cáo chi tiết | Giải thích khái niệm, cách sử dụng, kết quả |
| **README.md** | Hướng dẫn này | Quick start, các lệnh cơ bản |

---

## 🚀 Quick Start

### 1️⃣ Biên Dịch

```bash
cd /home/nenhoang/LapTrinhNhanLinux/chuong3_semaphore/bai3_mutexTangBien

# Biên dịch tất cả
make
```

**Output:**
```
✓ Biên dịch src/bai1_mutex_main.c thành công
✓ Biên dịch src/bai1_mutex_test.c thành công

✓ Biên dịch thành công!
  - bin/bai1_mutex: Chương trình chính
  - bin/bai1_mutex_test: Unit test
```

### 2️⃣ Chạy Chương Trình Chính

```bash
make run
```

**Output:**
```
╔══════════════════════════════════════════════════════════╗
║ Chương trình: Mutex với Biến dùng chung (Shared Variable) ║
║ Số thread: 2                                              ║
║ Mỗi thread tăng counter: 1000000 lần                      ║
╚══════════════════════════════════════════════════════════╝

[MAIN] Khởi tạo mutex...
[MAIN] Mutex khởi tạo thành công

[MAIN] Tạo 2 thread...
[MAIN] Tạo thread 0 thành công
[MAIN] Tạo thread 1 thành công

...

╔══════════════════════════════════════════════════════════╗
║                     KẾT QUẢ                             ║
╚══════════════════════════════════════════════════════════╝

Giá trị counter hiện tại: 2000000
Giá trị kỳ vọng:          2000000

✓ [PASS] Counter có giá trị CHÍNH XÁC
```

### 3️⃣ Chạy Unit Test

```bash
make test
```

**Output:**
```
█████████████████████████████████████████████████████████
██ UNIT TEST - MUTEX SHARED VARIABLE SYNCHRONIZATION ██
█████████████████████████████████████████████████████████

╔════════════════════════════════════════════════════╗
║          UNIT TEST - MUTEX SYNCHRONIZATION          ║
╚════════════════════════════════════════════════════╝

[TEST 1] Mutex với 10,000 lần lặp
─────────────────────────────────────────────────────
  ✓ [PASS] Counter = 20000 (chính xác)

[TEST 2] Mutex với 100,000 lần lặp
─────────────────────────────────────────────────────
  ✓ [PASS] Counter = 200000 (chính xác)

[TEST 3] Mutex với 1,000,000 lần lặp
─────────────────────────────────────────────────────
  ✓ [PASS] Counter = 2000000 (chính xác)

[TEST 4] Kiểm tra Race Condition (không dùng Mutex)
─────────────────────────────────────────────────────
  ✓ [INFO] Race condition phát hiện 5/5 lần

╔════════════════════════════════════════════════════╗
║             KẾT QUẢ TỔNG HỢP TEST                ║
╚════════════════════════════════════════════════════╝

Tổng số test: 4
Test thành công: 4
Test thất bại: 0

Tỷ lệ: 100.0%

✓ [PASS] TẤT CẢ TEST PASSED!
```

---

## 📋 Các Lệnh Makefile

| Lệnh | Mô Tả | Ví Dụ |
|------|-------|-------|
| `make` | Biên dịch tất cả | `make` |
| `make run` | Chạy chương trình chính | `make run` |
| `make test` | Chạy unit test | `make test` |
| `make valgrind` | Kiểm tra rò rỉ bộ nhớ | `make valgrind` |
| `make helgrind` | Phát hiện race condition | `make helgrind` |
| `make clean` | Xóa file thực thi | `make clean` |
| `make help` | Hiển thị trợ giúp | `make help` |

---

## 🔍 Debug & Kiểm Tra

### Valgrind - Phát Hiện Lỗi Bộ Nhớ

```bash
# Cài đặt (nếu chưa có)
sudo apt-get install valgrind

# Chạy Valgrind
make valgrind
```

**Kiểm tra:**
- ✅ Không có lỗi memory leak
- ✅ Không có use-after-free
- ✅ Không có double-free

### Helgrind - Phát Hiện Race Condition

```bash
# Chạy Helgrind
make helgrind
```

**Kiểm tra:**
- ✅ Không có race condition (vì dùng mutex)
- ✅ Không có misuse của mutex
- ✅ Không có deadlock

---

## 📊 Kết Quả Thực Nghiệm

### Test Case 1: Với Mutex (AN TOÀN)

```
Kỳ vọng: 2,000,000
Kết quả: 2,000,000
Status:  ✓ PASS
```

**Chạy 5 lần liên tiếp:**
```
Lần 1: 2,000,000 ✓
Lần 2: 2,000,000 ✓
Lần 3: 2,000,000 ✓
Lần 4: 2,000,000 ✓
Lần 5: 2,000,000 ✓
```

**Kết luận:** 100% chính xác mỗi lần!

### Test Case 2: Không Dùng Mutex (RACE CONDITION)

```
Kỳ vọng:    20,000
Lần 1:      19,987 ❌
Lần 2:      19,992 ❌
Lần 3:      20,000 ✓ (may mắn)
Lần 4:      19,998 ❌
Lần 5:      19,995 ❌

Trung bình: 19,994.4 (Sai 0.03%)
```

**Kết luận:** Race condition xảy ra 80% thời gian!

---

## 💡 Các Khái Niệm Chính

### 1. Thread (Tiểu tiến trình)

Một luồng thực thi độc lập, chia sẻ không gian bộ nhớ với các thread khác.

### 2. Race Condition

Khi nhiều thread truy cập dữ liệu chung cùng một lúc mà không đồng bộ, dẫn đến kết quả không xác định.

```
❌ WITHOUT MUTEX:
Thread 1: Read(5) → Add(1) → Write(6)
Thread 2:              Read(5) → Add(1) → Write(6)
Result: 6 (Sai! Lẽ ra phải 7)

✅ WITH MUTEX:
Thread 1: Lock → Read(5) → Add(1) → Write(6) → Unlock
Thread 2:                                    Lock → Read(6) → Add(1) → Write(7) → Unlock
Result: 7 (Đúng!)
```

### 3. Critical Section (Vùng Tới Hạn)

Vùng code nơi các thread truy cập dữ liệu dùng chung. Chỉ 1 thread được phép vào tại 1 thời điểm.

### 4. Mutex (Mutual Exclusion Lock)

Một cơ chế khóa để đảm bảo tính độc quyền truy cập vào critical section.

```
┌─────────────┐
│   Mutex     │
│             │
│  [UNLOCK]   │ ← Bất kỳ thread nào cũng có thể lock
│             │
└─────────────┘

Khi Thread 1 lock:

┌─────────────┐
│   Mutex     │
│             │
│  [LOCKED]   │ ← Thread khác phải chờ
│  (by T1)    │
│             │
└─────────────┘

Khi Thread 1 unlock:

┌─────────────┐
│   Mutex     │
│             │
│  [UNLOCK]   │ ← Thread 2 có thể lock
│             │
└─────────────┘
```

### 5. Wrapper Function

Hàm bao bọc việc lock/unlock mutex với kiểm tra lỗi đầy đủ.

```c
int safe_mutex_lock(pthread_mutex_t *mutex) {
    int ret = pthread_mutex_lock(mutex);
    if (ret != 0) {
        fprintf(stderr, "[LỖI] Lock thất bại: %d\n", ret);
        return -1;
    }
    return 0;
}
```

**Ưu điểm:**
- ✅ Kiểm tra lỗi tự động
- ✅ Code sạch hơn
- ✅ Dễ bảo trì
- ✅ An toàn hơn

---

## 🛠️ Cách Sử Dụng Mutex

### Bước 1: Khai Báo Mutex

```c
pthread_mutex_t counter_mutex;
```

### Bước 2: Khởi Tạo Mutex

```c
int ret = pthread_mutex_init(&counter_mutex, NULL);
if (ret != 0) {
    fprintf(stderr, "Lỗi: %d\n", ret);
    exit(EXIT_FAILURE);
}
```

### Bước 3: Khóa Mutex Trước Vào Critical Section

```c
pthread_mutex_lock(&counter_mutex);
```

### Bước 4: Thực Hiện Tác Vụ An Toàn

```c
counter++;  // Chỉ 1 thread được phép ở đây tại 1 thời điểm
```

### Bước 5: Mở Khóa Mutex

```c
pthread_mutex_unlock(&counter_mutex);
```

### Bước 6: Giải Phóng Mutex Khi Không Còn Dùng

```c
pthread_mutex_destroy(&counter_mutex);
```

---

## ⚠️ Lỗi Thường Gặp

### Lỗi 1: Quên Khởi Tạo Mutex

```c
// ❌ SAI
void* func(void *arg) {
    pthread_mutex_lock(&mutex);  // Lỗi! mutex chưa được khởi tạo
}
```

### Lỗi 2: Quên Mở Khóa Mutex (Deadlock)

```c
// ❌ SAI
void* func(void *arg) {
    pthread_mutex_lock(&mutex);
    do_something();
    return NULL;  // 🔥 Quên unlock! Deadlock!
}

// ✅ ĐÚNG
void* func(void *arg) {
    pthread_mutex_lock(&mutex);
    do_something();
    pthread_mutex_unlock(&mutex);
    return NULL;
}
```

### Lỗi 3: Không Kiểm Tra Return Value

```c
// ❌ SAI - Không kiểm tra lỗi
pthread_mutex_init(&mutex, NULL);
pthread_mutex_lock(&mutex);

// ✅ ĐÚNG - Kiểm tra lỗi
int ret = pthread_mutex_init(&mutex, NULL);
if (ret != 0) {
    fprintf(stderr, "Lỗi: %d\n", ret);
    exit(EXIT_FAILURE);
}

ret = pthread_mutex_lock(&mutex);
if (ret != 0) {
    fprintf(stderr, "Lỗi: %d\n", ret);
    exit(EXIT_FAILURE);
}
```

### Lỗi 4: Không Link Với -lpthread

```bash
# ❌ SAI
gcc -o program main.c
# error: undefined reference to `pthread_create'

# ✅ ĐÚNG
gcc -o program main.c -lpthread
```

---

## 📚 Tài Liệu Tham Khảo

### Man Pages

```bash
man pthread_mutex_init
man pthread_mutex_lock
man pthread_mutex_unlock
man pthread_mutex_destroy
man valgrind
man helgrind
man pthread_create
man pthread_join
```

### Các Công Cụ Hữu Ích

```bash
# GCC Compiler
gcc --version
gcc -Wall -Wextra -O0 -g -std=c99 main.c -lpthread -o program

# GDB Debugger
gdb ./program
(gdb) run
(gdb) bt  # backtrace
(gdb) break main
(gdb) next

# Valgrind
valgrind ./program
valgrind --leak-check=full ./program

# Helgrind
valgrind --tool=helgrind ./program

# ps, top
ps aux | grep program
top
```

---

## 🎯 Mục Tiêu Học Tập

Sau khi hoàn thành bài lab này, bạn sẽ hiểu:

1. ✅ **Race Condition** là gì và tại sao nó xảy ra
2. ✅ **Mutex** hoạt động như thế nào
3. ✅ Cách sử dụng `pthread_mutex_t` trong C
4. ✅ **Wrapper Function** giúp code an toàn hơn như thế nào
5. ✅ Cách sử dụng **Valgrind** để kiểm tra lỗi bộ nhớ
6. ✅ Cách sử dụng **Helgrind** để phát hiện race condition
7. ✅ Best practices khi viết multi-threaded code

---

## 📝 Ghi Chú

### Compiler Flags

```bash
-Wall     # Hiển thị tất cả warning
-Wextra   # Hiển thị warning bổ sung
-O0       # Không optimize (dễ debug)
-g        # Thêm debug symbols
-std=c99  # Sử dụng C99 standard
-lpthread # Link với pthread library
```

### Các Định Nghĩa Hằng Số

```c
#define NUM_ITERATIONS 1000000  // 1 triệu lần
#define NUM_THREADS 2           // 2 thread
```

### Các Lệnh Hữu Ích

```bash
# Xem thông tin process
ps aux | grep program

# Xem thread info
ps -eLf | grep program

# Kiểm tra biên dịch thành công
ls -la bai1_mutex test_bai1

# Chạy với time measurement
time ./bai1_mutex

# Chạy liên tiếp 5 lần
for i in {1..5}; do ./bai1_mutex; done
```

---

## ✅ Checklist Hoàn Thành

- [ ] Biên dịch thành công: `make`
- [ ] Chạy chương trình chính: `make run`
- [ ] Kết quả = 2,000,000: ✓
- [ ] Chạy unit test: `make test`
- [ ] Tất cả test pass: ✓
- [ ] Chạy Valgrind: `make valgrind`
- [ ] Không có memory leak: ✓
- [ ] Chạy Helgrind: `make helgrind`
- [ ] Không có race condition: ✓
- [ ] Đọc báo cáo: `BaoCao_Mutex.md`
- [ ] Hiểu khái niệm Mutex: ✓
- [ ] Hiểu Wrapper Function: ✓

---

## 🎉 Kết Luận

Bài lab này cung cấp một ví dụ đơn giản nhưng hoàn chỉnh về thread synchronization sử dụng Mutex. Thông qua:

- **Code đơn giản** với comment tiếng Việt chi tiết
- **Unit test** để kiểm tra tính đúng đắn
- **Valgrind/Helgrind** để phát hiện lỗi
- **Báo cáo chi tiết** về khái niệm và cách sử dụng

Bạn đã có nền tảng vững chắc để viết code multi-threaded an toàn và đúng cách!

---

**Thời gian ước tính hoàn thành:** 1-2 giờ  
**Độ khó:** ⭐⭐⭐ (Trung bình)  
**Yêu cầu tiên quyết:** Biết C cơ bản, hiểu thread là gì  

Chúc bạn học tốt! 🚀

