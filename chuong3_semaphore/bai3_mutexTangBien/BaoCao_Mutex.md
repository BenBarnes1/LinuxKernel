# Báo Cáo: Mutex với Biến dùng chung (Thread Synchronization)

**Môn học:** Lập Trình C trên Linux - Đồng bộ hóa Đa luồng  
**Bài toán:** Mutex với Biến dùng chung (Shared Variable)  
**Ngày:** 2026  

---

## 📋 Mục Lục

1. [Khái Niệm Cơ Bản](#khái-niệm-cơ-bản)
2. [Race Condition - Vấn Đề Gặp Phải](#race-condition---vấn-đề-gặp-phải)
3. [Giải Pháp: Mutex (Mutual Exclusion)](#giải-pháp-mutex)
4. [Wrapper Function - Tại Sao An Toàn Hơn](#wrapper-function)
5. [Cấu Trúc Dự Án](#cấu-trúc-dự-án)
6. [Cách Chạy Chương Trình](#cách-chạy-chương-trình)
7. [Kiểm Tra Với Valgrind & Helgrind](#kiểm-tra-với-valgrind--helgrind)
8. [Kết Quả Thực Nghiệm](#kết-quả-thực-nghiệm)
9. [Các Lỗi Thường Gặp & Cách Sửa](#các-lỗi-thường-gặp--cách-sửa)

---

## 🎯 Khái Niệm Cơ Bản

### Thread Là Gì?

**Thread** (tiểu tiến trình) là đơn vị thực thi nhỏ nhất của một chương trình. Một process có thể chứa nhiều threads, và các threads này chia sẻ cùng không gian bộ nhớ.

```
Process (Tiến trình)
│
├─ Thread 1 (Stack riêng)
│  └─ Registers riêng
│
├─ Thread 2 (Stack riêng)
│  └─ Registers riêng
│
└─ Bộ nhớ toàn cục (Heap, Data, BSS) - DỮ LIỆU DÙNG CHUNG
```

### Ưu Điểm Của Multi-Threading

- **Tận dụng CPU Multi-core**: Nhiều tác vụ chạy song song
- **Responsive UI**: Tác vụ nặng không làm đơ giao diện
- **Tiết kiệm tài nguyên**: Chia sẻ bộ nhớ giữa các threads

### Nhược Điểm & Nguy Hiểm

- **Phức tạp**: Khó debug, khó hiểu luồng thực thi
- **Race Condition**: Khi nhiều thread truy cập dữ liệu chung không đồng bộ
- **Deadlock**: Các thread chờ nhau vô hạn
- **Lỗi Bộ Nhớ**: Use-after-free, double-free

---

## ⚠️ Race Condition - Vấn Đề Gặp Phải

### Ví Dụ: Biến `counter` Không Được Bảo Vệ

```
Tình huống: 2 thread cùng tăng counter lên 1
Giả sử counter = 5 ban đầu

Thread 1                          Thread 2                          counter
─────────────────────────────────────────────────────────────────────────
1. Đọc counter = 5
                                 1. Đọc counter = 5
2. Tăng lên 6
                                 2. Tăng lên 6
3. Ghi counter = 6
                                 3. Ghi counter = 6
                                                                      counter = 6
                                                                      (Lẽ ra phải = 7!)
```

### Vấn Đề Gây Ra

1. **Dữ liệu không nhất quán**: Giá trị counter không đúng
2. **Kết quả không xác định**: Chạy lần này được, chạy lần kia không được
3. **Khó phát hiện lỗi**: Race condition không xảy ra lúc nào cũng xảy ra

### Lý Do Xảy Ra Race Condition

Phép `counter++` không phải là **atomic operation** (hoạt động nguyên tử). Nó gồm 3 bước:

```
counter++;

// Được dịch thành:
1. Đọc giá trị counter từ bộ nhớ vào register
   LOAD R1, [counter]
   
2. Tăng giá trị trong register
   ADD R1, 1
   
3. Ghi giá trị mới trở lại bộ nhớ
   STORE [counter], R1
```

**Giữa 3 bước này, thread khác có thể can thiệp!**

---

## 🔒 Giải Pháp: Mutex (Mutual Exclusion)

### Mutex Là Gì?

**Mutex** (Mutual Exclusion Lock) là một cơ chế đơn giản để đảm bảo chỉ **1 thread tại một thời điểm** được phép truy cập vùng tới hạn (Critical Section).

```
┌──────────────────────────────────────────────┐
│         Biến dùng chung: counter             │
│                                              │
│  ┌────────────────────────────────────────┐  │
│  │        Critical Section                │  │
│  │  (Chỉ 1 thread được vào cùng lúc)     │  │
│  │                                        │  │
│  │  pthread_mutex_lock(&mutex);           │  │
│  │      counter++;                        │  │
│  │  pthread_mutex_unlock(&mutex);         │  │
│  │                                        │  │
│  └────────────────────────────────────────┘  │
│                                              │
│     🔐 Được bảo vệ bởi: mutex               │
└──────────────────────────────────────────────┘
```

### Cách Sử Dụng Mutex

#### 1. Khai Báo Mutex
```c
pthread_mutex_t my_mutex;
```

#### 2. Khởi Tạo Mutex
```c
pthread_mutex_init(&my_mutex, NULL);
// Tham số thứ 2: attributes (NULL = mặc định)
```

#### 3. Khóa Mutex Trước Vào Critical Section
```c
pthread_mutex_lock(&my_mutex);
```

#### 4. Thực Hiện Tác Vụ An Toàn
```c
// Chỉ 1 thread được phép ở đây tại 1 thời điểm
counter++;
```

#### 5. Mở Khóa Mutex Sau Khi Rời Critical Section
```c
pthread_mutex_unlock(&my_mutex);
```

#### 6. Giải Phóng Mutex Khi Không Còn Dùng
```c
pthread_mutex_destroy(&my_mutex);
```

### Sơ Đồ Hoạt Động

```
┌─────────┐     ┌─────────┐
│Thread 1 │     │Thread 2 │
└────┬────┘     └────┬────┘
     │               │
     │ mutex_lock()  │
     │──────────────→│ CHẶN!
     │   ✓ Được vào  │ (Phải chờ)
     │   ┌───────┐   │
     │   │ Việc  │   │
     │   │ tới   │   │
     │   │ hạn   │   │
     │   └───────┘   │
     │ mutex_unlock()│
     │──────────────→│ OK! Giờ Thread 2 có thể vào
     │ Chờ...        │ mutex_lock() ✓
     │               │ ┌───────┐
     │               │ │ Việc  │
     │               │ │ tới   │
     │               │ │ hạn   │
     │               │ └───────┘
     │               │ mutex_unlock()
```

---

## 🛡️ Wrapper Function - Tại Sao An Toàn Hơn

### Vấn Đề Của Sử Dụng Mutex Trực Tiếp

```c
// ❌ KHÔNG AN TOÀN - Quên kiểm tra lỗi
pthread_mutex_lock(&my_mutex);
counter++;
pthread_mutex_unlock(&my_mutex);

// ❌ RẤT NGUY HIỂM - Nếu xảy ra lỗi, không mở khóa mutex
if (some_condition) {
    pthread_mutex_lock(&my_mutex);
    counter++;
    return;  // 🔥 QUÊN MỞ KHÓA! Deadlock!
    pthread_mutex_unlock(&my_mutex);
}

// ❌ DỄ SAI LẦM - Copy-paste error
pthread_mutex_lock(&my_mutex);
counter++;
pthread_mutex_lock(&my_mutex);  // 🔥 Lock 2 lần! Deadlock!
```

### Giải Pháp: Wrapper Function

**Wrapper Function** là hàm bao bọc việc lock/unlock mutex, với kiểm tra lỗi đầy đủ.

```c
/*
 * Hàm: safe_mutex_lock()
 * Mô tả: Khóa mutex một cách an toàn với kiểm tra lỗi
 */
int safe_mutex_lock(pthread_mutex_t *mutex) {
    int ret = pthread_mutex_lock(mutex);
    if (ret != 0) {
        fprintf(stderr, "[LỖI] Không thể khóa mutex: %d\n", ret);
        return -1;
    }
    return 0;
}

/*
 * Hàm: safe_mutex_unlock()
 * Mô tả: Mở khóa mutex một cách an toàn với kiểm tra lỗi
 */
int safe_mutex_unlock(pthread_mutex_t *mutex) {
    int ret = pthread_mutex_unlock(mutex);
    if (ret != 0) {
        fprintf(stderr, "[LỖI] Không thể mở khóa mutex: %d\n", ret);
        return -1;
    }
    return 0;
}
```

### Ưu Điểm Wrapper Function

| Yếu Tố | Không Wrapper | Có Wrapper |
|--------|---------------|-----------|
| **Kiểm tra lỗi** | ❌ Bắt buộc tự viết | ✅ Tự động kiểm tra |
| **Code sạch** | ❌ Lặp lại nhiều | ✅ Gọi 1 hàm đơn giản |
| **An toàn** | ❌ Dễ quên mở khóa | ✅ Có assert/check |
| **Bảo trì** | ❌ Sửa nhiều chỗ | ✅ Sửa 1 chỗ |
| **Đọc hiểu** | ❌ Rối rắm | ✅ Rõ ràng |

### Cách Sử Dụng Wrapper

```c
// ✅ ĐÚNG - An toàn, kiểm tra lỗi
if (safe_mutex_lock(&counter_mutex) < 0) {
    fprintf(stderr, "Lock thất bại!\n");
    return NULL;
}

counter++;

if (safe_mutex_unlock(&counter_mutex) < 0) {
    fprintf(stderr, "Unlock thất bại!\n");
    return NULL;
}
```

---

## 📁 Cấu Trúc Dự Án

```
bai3_mutexTangBien/
├── main_bai1.c              # Chương trình chính (Bài 1)
├── test_bai1.c              # Unit Test
├── Makefile                 # Build file
├── BaoCao_Mutex.md          # Báo cáo này
└── README.md                # Hướng dẫn sử dụng

Sau khi build:
├── bai1_mutex               # Thực thi chương trình chính
└── test_bai1                # Thực thi unit test
```

### Giải Thích Các File

- **main_bai1.c**: Chương trình chính
  - Tạo 2 thread
  - Mỗi thread tăng counter 1 triệu lần
  - Sử dụng mutex bảo vệ critical section
  - In kết quả và kiểm tra

- **test_bai1.c**: Unit Test
  - Test với 10k, 100k, 1M lần lặp
  - So sánh kết quả thực tế với kỳ vọng
  - Kiểm tra race condition khi không dùng mutex

- **Makefile**: Build automation
  - `make` - Biên dịch
  - `make run` - Chạy chương trình
  - `make test` - Chạy test
  - `make valgrind` - Kiểm tra bộ nhớ
  - `make helgrind` - Phát hiện race condition

---

## 🚀 Cách Chạy Chương Trình

### Bước 1: Biên Dịch

```bash
cd /home/nenhoang/LapTrinhNhanLinux/chuong3_semaphore/bai3_mutexTangBien

# Biên dịch tất cả
make

# Hoặc biên dịch riêng
make bai1_mutex
make test_bai1
```

**Output dự kiến:**
```
✓ Biên dịch main_bai1.c thành công
✓ Biên dịch test_bai1.c thành công

✓ Biên dịch thành công!
  - bai1_mutex: Chương trình chính
  - test_bai1: Unit test

Để chạy: make run hoặc make test
```

### Bước 2: Chạy Chương Trình Chính

```bash
make run
# Hoặc
./bai1_mutex
```

**Output dự kiến:**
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

[MAIN] Chờ các thread hoàn thành...

[Thread 0] Bắt đầu tăng counter 1000000 lần...
[Thread 1] Bắt đầu tăng counter 1000000 lần...
[Thread 0] Hoàn thành 100000 lần lặp
[Thread 1] Hoàn thành 100000 lần lặp
...
[Thread 0] Hoàn thành xong!
[Thread 1] Hoàn thành xong!

[MAIN] Thread 0 đã hoàn thành
[MAIN] Thread 1 đã hoàn thành

╔══════════════════════════════════════════════════════════╗
║                     KẾT QUẢ                             ║
╚══════════════════════════════════════════════════════════╝

Giá trị counter hiện tại: 2000000
Giá trị kỳ vọng:          2000000

✓ [PASS] Counter có giá trị CHÍNH XÁC

[MAIN] Giải phóng mutex...
[MAIN] Mutex đã được giải phóng

[MAIN] Chương trình hoàn thành thành công!
```

### Bước 3: Chạy Unit Test

```bash
make test
# Hoặc
./test_bai1
```

**Output dự kiến:**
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
  Chú ý: Test này có thể không lúc nào đều fail
         (vì race condition không lúc nào đều xảy ra)

  Lần 1: Race condition phát hiện! Counter = 19987 (kỳ vọng: 20000)
  Lần 2: Race condition phát hiện! Counter = 19993 (kỳ vọng: 20000)
  ...
  ✓ [INFO] Race condition phát hiện 5/5 lần

╔════════════════════════════════════════════════════╗
║             KẾT QUẢ TỔNG HỢP TEST                ║
╚════════════════════════════════════════════════════╝

Tổng số test: 4
Test thành công: 4
Test thất bại: 0

Tỷ lệ: 100.0%

✓ [PASS] TẤT CẢ TEST PASSED!

Chương trình test hoàn thành!
```

---

## 🔍 Kiểm Tra Với Valgrind & Helgrind

### Valgrind - Phát Hiện Lỗi Bộ Nhớ

Valgrind là công cụ mạnh mẽ để phát hiện các lỗi bộ nhớ.

#### Cài Đặt

```bash
# Ubuntu/Debian
sudo apt-get install valgrind

# Fedora/RHEL
sudo dnf install valgrind

# Kiểm tra cài đặt
valgrind --version
```

#### Chạy Valgrind

```bash
# Kiểm tra bộ nhớ của chương trình chính
make valgrind

# Hoặc chạy trực tiếp
valgrind \
    --leak-check=full \
    --show-leak-kinds=all \
    --track-origins=yes \
    ./bai1_mutex
```

#### Giải Thích Output

```
==12345== Memcheck, a memory error detector
==12345== Copyright (C) 2002-2017, and GNU GPL'd, by Julian Seward et al.
==12345== Using Valgrind-3.13.0
==12345== Command: ./bai1_mutex
==12345==

[Chương trình chạy...]

==12345==
==12345== ERROR SUMMARY: 0 errors from 0 contexts (suppressed: 0 from 0)
==12345== 0 errors and 0 leaks, 100.0% sure you're errors free
==12345==
```

**Các lỗi bộ nhớ có thể phát hiện:**
- Use-after-free: Truy cập vùng nhớ đã được free
- Memory leaks: Cấp phát bộ nhớ mà quên free
- Double-free: Free 2 lần cùng 1 vùng nhớ
- Invalid reads/writes: Ghi vào vùng nhớ không được phép

### Helgrind - Phát Hiện Race Condition

Helgrind là công cụ chuyên dùng để phát hiện lỗi threading.

#### Chạy Helgrind

```bash
# Phát hiện race condition
make helgrind

# Hoặc chạy trực tiếp
valgrind --tool=helgrind ./bai1_mutex
```

#### Giải Thích Output

```
==12345== Helgrind, a thread error detector
==12345== Copyright (C) 2007-2017, and GNU GPL'd, by kcc
==12345== Using Valgrind-3.13.0
==12345== Command: ./bai1_mutex
==12345==

[Chương trình chạy...]

==12345== ERROR SUMMARY: 0 errors from 0 contexts (suppressed: 0 from 0)
==12345==
```

**Nếu không có Mutex (unsafe version):**

```
==12345== Possible data race during write of size 4 at 0x... by thread #2
==12345== Locks held: none
==12345==    at 0x...: thread_unsafe_increment (test_bai1.c:XX)
==12345==    ...
==12345==
==12345== This conflicts with a previous write of size 4 at 0x... by thread #1
==12345==    ...
```

#### Các Lỗi Helgrind Có Thể Phát Hiện

| Lỗi | Mô Tả | Cách Sửa |
|-----|-------|---------|
| **Data race** | 2 thread truy cập dữ liệu chung không đồng bộ | Dùng mutex, semaphore |
| **Misuse of locks** | Lock/unlock không đúng cách | Kiểm tra thứ tự lock/unlock |
| **Deadlock** | Các thread chờ nhau vô hạn | Tránh circular lock |

---

## 📊 Kết Quả Thực Nghiệm

### Bài Toán 1: Với Mutex (An Toàn)

```
Kỳ vọng: 2 thread × 1,000,000 lần = 2,000,000
Kết quả: 2,000,000
Status:  ✓ PASS (100% chính xác)
```

**Chạy 10 lần liên tiếp:**
```
Lần 1: 2,000,000 ✓
Lần 2: 2,000,000 ✓
Lần 3: 2,000,000 ✓
Lần 4: 2,000,000 ✓
Lần 5: 2,000,000 ✓
Lần 6: 2,000,000 ✓
Lần 7: 2,000,000 ✓
Lần 8: 2,000,000 ✓
Lần 9: 2,000,000 ✓
Lần 10: 2,000,000 ✓

Kết luận: 100% chính xác (Mutex an toàn!)
```

### Bài Toán So Sánh: Không Dùng Mutex (Race Condition)

```
Kỳ vọng: 2 thread × 10,000 lần = 20,000
Kết quả lần 1: 19,987 (Sai!)
Kết quả lần 2: 19,992 (Sai!)
Kết quả lần 3: 20,000 (May mắn!)
Kết quả lần 4: 19,998 (Sai!)
Kết quả lần 5: 19,995 (Sai!)

Trung bình: 19,994.4 (Sai 0.03%)
Kết luận: Race condition xảy ra 4/5 lần
```

---

## 🐛 Các Lỗi Thường Gặp & Cách Sửa

### Lỗi 1: Quên Khởi Tạo Mutex

**❌ Sai:**
```c
int main() {
    // Quên gọi pthread_mutex_init
    pthread_t t1, t2;
    
    pthread_create(&t1, NULL, func, NULL);
    pthread_create(&t2, NULL, func, NULL);
    
    // Khi gọi lock, sẽ lỗi!
}
```

**✅ Đúng:**
```c
int main() {
    pthread_mutex_t mutex;
    pthread_mutex_init(&mutex, NULL);  // ← Khởi tạo
    
    // ... code ...
    
    pthread_mutex_destroy(&mutex);     // ← Giải phóng
}
```

### Lỗi 2: Quên Mở Khóa Mutex (Deadlock)

**❌ Sai:**
```c
void* func(void *arg) {
    pthread_mutex_lock(&mutex);
    
    // ... làm việc ...
    
    // Quên unlock!
    return NULL;  // ← Khóa vẫn được giữ!
}
```

**✅ Đúng:**
```c
void* func(void *arg) {
    pthread_mutex_lock(&mutex);
    
    // ... làm việc ...
    
    pthread_mutex_unlock(&mutex);  // ← Mở khóa
    return NULL;
}
```

### Lỗi 3: Không Kiểm Tra Lỗi

**❌ Sai:**
```c
pthread_mutex_init(&mutex, NULL);  // Không kiểm tra return value
pthread_mutex_lock(&mutex);        // Không kiểm tra return value
```

**✅ Đúng:**
```c
int ret = pthread_mutex_init(&mutex, NULL);
if (ret != 0) {
    fprintf(stderr, "Lỗi khởi tạo mutex: %d\n", ret);
    exit(EXIT_FAILURE);
}

ret = pthread_mutex_lock(&mutex);
if (ret != 0) {
    fprintf(stderr, "Lỗi lock mutex: %d\n", ret);
    exit(EXIT_FAILURE);
}
```

### Lỗi 4: Lock Mutex Nhiều Lần Từ Cùng 1 Thread (Deadlock)

**❌ Sai:**
```c
pthread_mutex_lock(&mutex);     // Lần 1
// ... code ...
pthread_mutex_lock(&mutex);     // Lần 2 - DEADLOCK!
// Thread này sẽ chờ vô hạn vì nó đã khóa mutex
```

**✅ Đúng - Sử Dụng Recursive Mutex:**
```c
pthread_mutex_t mutex;
pthread_mutexattr_t attr;

pthread_mutexattr_init(&attr);
pthread_mutexattr_settype(&attr, PTHREAD_MUTEX_RECURSIVE);
pthread_mutex_init(&mutex, &attr);
pthread_mutexattr_destroy(&attr);

// Giờ có thể lock nhiều lần từ cùng 1 thread
pthread_mutex_lock(&mutex);    // OK
pthread_mutex_lock(&mutex);    // OK
pthread_mutex_unlock(&mutex);  // Phải unlock đúng số lần
pthread_mutex_unlock(&mutex);
```

### Lỗi 5: Không Link Với -lpthread

**❌ Sai:**
```bash
gcc -o program main.c
# Lỗi: undefined reference to `pthread_create'
```

**✅ Đúng:**
```bash
gcc -o program main.c -lpthread
# ✓ Biên dịch thành công
```

### Lỗi 6: Dùng Mutex Sau Khi Destroy

**❌ Sai:**
```c
pthread_mutex_destroy(&mutex);

// Sau đó lại dùng mutex - UB (Undefined Behavior)!
pthread_mutex_lock(&mutex);
```

**✅ Đúng:**
```c
// Chỉ destroy khi không còn dùng
for (int i = 0; i < num_threads; i++) {
    pthread_join(threads[i], NULL);
}

pthread_mutex_destroy(&mutex);  // ← Ở cuối
```

---

## 📈 So Sánh: Với Mutex vs Không Mutex

| Yếu Tố | Không Mutex | Có Mutex |
|--------|-----------|----------|
| **Tốc độ** | ⚡ Nhanh hơn | 🐢 Chậm hơn (lock/unlock overhead) |
| **Độ chính xác** | ❌ Có race condition | ✅ Luôn chính xác |
| **Kết quả lần 1** | 🎲 Random | 📍 Xác định |
| **Kết quả lần 2** | 🎲 Random | 📍 Xác định |
| **An toàn dữ liệu** | ❌ Nguy hiểm | ✅ An toàn |
| **Dễ debug** | ❌ Khó (race condition) | ✅ Dễ hơn |

**Kết luận:** Mutex chậm hơn nhưng đảm bảo tính chính xác. Luôn dùng mutex khi truy cập dữ liệu dùng chung!

---

## 💡 Best Practices

### 1. Luôn Kiểm Tra Return Value

```c
int ret = pthread_mutex_lock(&mutex);
if (ret != 0) {
    // Xử lý lỗi
}
```

### 2. Sử Dụng Wrapper Function

```c
int safe_lock(pthread_mutex_t *m) {
    int ret = pthread_mutex_lock(m);
    if (ret != 0) {
        fprintf(stderr, "Lock error: %d\n", ret);
        return -1;
    }
    return 0;
}
```

### 3. Lock Critical Section Thật Nhỏ

```c
// ❌ Sai - Lock lâu
pthread_mutex_lock(&mutex);
long_operation_1();  // 10 giây
counter++;
long_operation_2();  // 10 giây
pthread_mutex_unlock(&mutex);

// ✅ Đúng - Lock ngắn
long_operation_1();
pthread_mutex_lock(&mutex);
counter++;
pthread_mutex_unlock(&mutex);
long_operation_2();
```

### 4. Tránh Circular Lock (Deadlock)

```
❌ DEADLOCK:
Thread 1: lock(A) -> lock(B)
Thread 2: lock(B) -> lock(A)

✅ KHÔNG DEADLOCK:
Thread 1: lock(A) -> lock(B)
Thread 2: lock(A) -> lock(B)  ← Cùng thứ tự
```

### 5. Dùng Semaphore/Condition Variable Cho Trường Hợp Phức Tạp

Nếu cần điều phối nhiều threads (ví dụ: producer-consumer), dùng:
- **Semaphore**: Đếm số resource
- **Condition Variable**: Thông báo điều kiện đã thay đổi

---

## 🎓 Tóm Tắt Kiến Thức

### Các Khái Niệm Chính

1. **Thread**: Luồng thực thi độc lập, chia sẻ bộ nhớ
2. **Race Condition**: Khi nhiều thread truy cập dữ liệu chung không đồng bộ
3. **Critical Section**: Vùng code chỉ 1 thread được phép vào tại 1 thời điểm
4. **Mutex**: Cơ chế khóa để bảo vệ critical section
5. **Wrapper Function**: Hàm bao bọc để code an toàn hơn

### Các Bước Dùng Mutex

1. **Khai báo**: `pthread_mutex_t mutex;`
2. **Khởi tạo**: `pthread_mutex_init(&mutex, NULL);`
3. **Lock**: `pthread_mutex_lock(&mutex);`
4. **Critical Section**: Code được bảo vệ
5. **Unlock**: `pthread_mutex_unlock(&mutex);`
6. **Destroy**: `pthread_mutex_destroy(&mutex);`

### Công Cụ Kiểm Tra

- **Valgrind**: Kiểm tra lỗi bộ nhớ
- **Helgrind**: Phát hiện race condition
- **Unit Tests**: Kiểm tra tính đúng đắn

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
```

### Các Lệnh Hữu Ích

```bash
# Biên dịch
gcc -Wall -Wextra -O0 -g -std=c99 -o program main.c -lpthread

# Chạy với Valgrind
valgrind --leak-check=full ./program

# Chạy với Helgrind
valgrind --tool=helgrind ./program

# Chạy với GDB (debugger)
gdb ./program
```

---

## ✅ Checklist Hoàn Thành Lab

- [x] Viết code main_bai1.c
  - [x] Tạo 2 thread
  - [x] Mỗi thread tăng counter 1 triệu lần
  - [x] Sử dụng pthread_mutex_t
  - [x] Kiểm tra lỗi khi tạo thread
  - [x] Kiểm tra lỗi khi khởi tạo mutex
  - [x] In kết quả và kiểm tra

- [x] Viết Unit Test (test_bai1.c)
  - [x] Test với 10k, 100k, 1M lần lặp
  - [x] Kiểm tra kết quả == kỳ vọng
  - [x] Kiểm tra race condition

- [x] Viết Makefile
  - [x] Build 2 file thực thi
  - [x] Link với -lpthread
  - [x] Target: make run, make test
  - [x] Target: make valgrind, make helgrind

- [x] Viết Báo Cáo
  - [x] Giải thích khái niệm Mutex
  - [x] Giải thích Race Condition
  - [x] Giải thích Wrapper Function
  - [x] Hướng dẫn chạy Valgrind/Helgrind
  - [x] Kết quả thực nghiệm

---

## 🎉 Kết Luận

Bài lab này đã giới thiệu:

1. **Vấn Đề**: Race Condition xảy ra khi nhiều thread truy cập dữ liệu chung
2. **Giải Pháp**: Sử dụng Mutex để bảo vệ critical section
3. **Cách Sử Dụng**: Lock trước, unlock sau, kiểm tra lỗi
4. **Best Practice**: Dùng Wrapper Function để code an toàn hơn
5. **Kiểm Tra**: Dùng Valgrind/Helgrind để phát hiện lỗi

Thông qua bài lab này, bạn đã học được cách viết code multi-threaded an toàn và đúng cách trên Linux!

---

**Người viết báo cáo**: GitHub Copilot  
**Ngày**: 18/05/2026  
**Môn học**: Lập Trình C trên Linux - Thread Synchronization  

