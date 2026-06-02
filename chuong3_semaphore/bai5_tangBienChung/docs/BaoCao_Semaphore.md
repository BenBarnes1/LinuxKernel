# Báo Cáo: Multithreading với Semaphore

## 1. Giới thiệu

Bài lab này xây dựng một chương trình C đa luồng (multithreading) sử dụng **Semaphore** để đồng bộ hóa (synchronization) ba luồng cùng tăng một biến chung một cách an toàn.

---

## 2. Kiến trúc Semaphore trong Code

### 2.1 Hai loại Semaphore được sử dụng

#### a) **Mutex Semaphore** (`sem_mutex`)
- **Khởi tạo**: `sem_init(&sem_mutex, 0, 1)` - giá trị ban đầu = 1
- **Mục đích**: Bảo vệ vùng Critical Section (biến chung và ghi file)
- **Cách hoạt động**:
  - `sem_wait(&sem_mutex)`: Giảm giá trị, nếu = 0 thì chặn luồng hiện tại
  - `sem_post(&sem_mutex)`: Tăng giá trị, tín hiệu cho luồng chờ tiếp theo

#### b) **Turn-Taking Semaphores** (`sem_thread_order[3]`)
- **Khởi tạo**:
  - Thread 0: `sem_init(&sem_thread_order[0], 0, 1)` → Bắt đầu ngay
  - Thread 1: `sem_init(&sem_thread_order[1], 0, 0)` → Chờ
  - Thread 2: `sem_init(&sem_thread_order[2], 0, 0)` → Chờ
- **Mục đích**: Đảm bảo 3 thread chạy lần lượt (0 → 1 → 2 → 0 → ...)
- **Cách hoạt động**:
  - Thread thực hiện công việc của nó
  - Thread đó gọi `sem_post(&sem_thread_order[next_thread_id])` để tín hiệu cho thread tiếp theo

### 2.2 Quy trình hoạt động

```
Lặp lại 10 lần với mỗi thread:
┌─────────────────────────────────────────────────────────────┐
│ 1. sem_wait(&sem_thread_order[thread_id])                   │
│    → Chờ đến lượt                                            │
└─────────────────────────────────────────────────────────────┘
                            │
                            ↓
┌─────────────────────────────────────────────────────────────┐
│ 2. sem_wait(&sem_mutex)                                     │
│    → Vào Critical Section (được cập nhật độc quyền)         │
└─────────────────────────────────────────────────────────────┘
                            │
                            ↓
┌─────────────────────────────────────────────────────────────┐
│ 3. counter++                                                │
│    → Tăng biến chung                                        │
└─────────────────────────────────────────────────────────────┘
                            │
                            ↓
┌─────────────────────────────────────────────────────────────┐
│ 4. fprintf(file, ...)                                       │
│    → Ghi vào file trong Critical Section                    │
│    → Số lẻ → output1.txt                                    │
│    → Số chẵn → output2.txt                                  │
└─────────────────────────────────────────────────────────────┘
                            │
                            ↓
┌─────────────────────────────────────────────────────────────┐
│ 5. fflush(target_file)                                      │
│    → Đảm bảo dữ liệu ghi ngay vào đĩa                       │
└─────────────────────────────────────────────────────────────┘
                            │
                            ↓
┌─────────────────────────────────────────────────────────────┐
│ 6. sem_post(&sem_mutex)                                     │
│    → Ra khỏi Critical Section                               │
└─────────────────────────────────────────────────────────────┘
                            │
                            ↓
┌─────────────────────────────────────────────────────────────┐
│ 7. sem_post(&sem_thread_order[next_thread_id])              │
│    → Tín hiệu cho thread tiếp theo (0→1→2→0)                │
└─────────────────────────────────────────────────────────────┘
```

---

## 3. Race Condition và Cách Ngăn Chặn

### 3.1 Hiện tượng Race Condition là gì?

**Race Condition** xảy ra khi **nhiều luồng cùng truy cập dữ liệu chung mà không có sự bảo vệ**, dẫn đến:
- **Mất dữ liệu**: Một luồng ghi đè kết quả của luồng khác
- **Trùng lặp**: Cùng một giá trị được ghi nhiều lần
- **Nhảy số**: Một số bị bỏ qua
- **Mất tính nhất quán**: Dữ liệu bị hỏng

### Ví dụ Race Condition (KHÔNG CÓ Semaphore)

```c
// Counter bắt đầu = 0
// Thread 1 đang thực hiện: counter++
// Thread 2 đang thực hiện: counter++

// Diễn biến:
// 1. Thread 1 đọc counter = 0
// 2. Thread 2 đọc counter = 0  ← BUG! Cả 2 đều thấy 0
// 3. Thread 1 tính 0+1=1, ghi counter = 1
// 4. Thread 2 tính 0+1=1, ghi counter = 1
// ✗ Kết quả: counter = 1 (lẽ ra phải = 2)
```

### 3.2 Cách ngăn chặn Race Condition

#### **Phương pháp 1: Mutex (Semaphore = 1)**

```c
sem_wait(&sem_mutex);     // Khóa
{
    // CRITICAL SECTION: Chỉ 1 luồng vào lúc này
    counter++;
    fprintf(file, "Thread %d: counter = %d\n", thread_id, counter);
}
sem_post(&sem_mutex);     // Mở khóa
```

**Đảm bảo**:
- ✅ Chỉ 1 luồng có thể vào Critical Section tại một thời điểm
- ✅ Các thao tác `counter++` và `fprintf()` được thực hiện **nguyên tử (atomically)**
- ✅ Luồng khác phải chờ cho đến khi luồng hiện tại hoàn tất

#### **Phương pháp 2: Turn-Taking (Semaphore Array)**

```c
// Đảm bảo 3 thread chạy lần lượt: 0 → 1 → 2 → 0 → ...
sem_wait(&sem_thread_order[thread_id]);      // Chờ đến lượt
{
    // Công việc của thread
    increment_and_write(data, thread_id);
}
sem_post(&sem_thread_order[(thread_id + 1) % 3]);  // Tín hiệu cho thread tiếp theo
```

---

## 4. Chi tiết Code và Bảo vệ Critical Section

### 4.1 Hàm `increment_and_write()` trong sync_utils.c

```c
void increment_and_write(shared_data_t *data, int thread_id)
{
    int next_thread_id;

    /* Chờ đến lượt của thread này */
    if (sem_wait(&data->sem_thread_order[thread_id]) == -1) {
        perror("sem_wait");
        return;
    }

    /* ════════════════════════════════════════════ */
    /* VÀO CRITICAL SECTION                        */
    /* ════════════════════════════════════════════ */
    if (sem_wait(data->sem_mutex) == -1) {
        perror("sem_wait mutex");
        return;
    }

    /* Tăng biến chung */
    data->counter++;
    int current_value = data->counter;

    /* Ghi vào file (CẬP NHẬT CÙNG LÚC VỚI COUNTER) */
    FILE *target_file = (current_value % 2 == 0) ? data->file1 : data->file2;
    if (fprintf(target_file, "Thread %d: counter = %d\n", thread_id, current_value) < 0) {
        perror("fprintf");
    }
    fflush(target_file);  /* Ghi ngay vào đĩa */

    /* ════════════════════════════════════════════ */
    /* RA KHỎI CRITICAL SECTION                    */
    /* ════════════════════════════════════════════ */
    if (sem_post(data->sem_mutex) == -1) {
        perror("sem_post mutex");
        return;
    }

    /* Tín hiệu cho thread tiếp theo */
    next_thread_id = (thread_id + 1) % 3;
    if (sem_post(&data->sem_thread_order[next_thread_id]) == -1) {
        perror("sem_post");
        return;
    }
}
```

### 4.2 Tại sao ghi file trong Critical Section?

```
❌ KHÔNG AN TOÀN:
────────────────────────────────────────────
| Thread 1: counter = 1          |
| Thread 2: counter = 2          |  ← Thread 2 có thể xen vào giữa
| Thread 1 ghi file              |
| Thread 2 ghi file              |
────────────────────────────────────────────
→ File có thể không khớp với counter

✅ AN TOÀN (trong Critical Section):
────────────────────────────────────────────
| Thread 1: counter++; fprintf(file);     |  ← Nguyên tử!
| sem_post();                              |
| Thread 2: counter++; fprintf(file);     |  ← Nguyên tử!
| sem_post();                              |
────────────────────────────────────────────
→ Dữ liệu luôn khớp nhau
```

---

## 5. Error Handling (Xử lý Lỗi)

### 5.1 Kiểm tra mọi lệnh gọi hệ thống

```c
/* Kiểm tra pthread_create() */
if (pthread_create(&threads[i], NULL, thread_function, ...) != 0) {
    perror("pthread_create");
    return EXIT_FAILURE;
}

/* Kiểm tra sem_init() */
if (sem_init(data->sem_mutex, 0, 1) == -1) {
    perror("sem_init mutex");
    return NULL;
}

/* Kiểm tra fopen() */
data->file1 = fopen(file1_path, "a");
if (data->file1 == NULL) {
    perror("fopen file1");
    return NULL;
}

/* Kiểm tra pthread_join() */
if (pthread_join(threads[i], NULL) != 0) {
    perror("pthread_join");
    return EXIT_FAILURE;
}
```

### 5.2 Dọn dẹp tài nguyên (Cleanup)

```c
void cleanup_shared_data(shared_data_t *data)
{
    if (data == NULL) return;

    /* Destroy semaphores */
    if (data->sem_mutex != NULL) {
        sem_destroy(data->sem_mutex);
        free(data->sem_mutex);
    }

    if (data->sem_thread_order != NULL) {
        for (int i = 0; i < 3; i++) {
            sem_destroy(&data->sem_thread_order[i]);
        }
        free(data->sem_thread_order);
    }

    /* Đóng file */
    if (data->file1 != NULL) fclose(data->file1);
    if (data->file2 != NULL) fclose(data->file2);

    /* Giải phóng bộ nhớ */
    free(data);
}
```

---

## 6. Unit Testing

### 6.1 Cách hoạt động của test

File `tests/test_concurrency.c` kiểm tra:

1. **Đọc cả 2 output file**
2. **Parse** các dòng để lấy giá trị counter
3. **Kiểm tra**:
   - ✅ Không có số bị mất (missing numbers)
   - ✅ Không có trùng lặp (duplicate numbers)
   - ✅ Không có nhảy số (skipped numbers)
   - ✅ Tất cả 30 giá trị từ 1-30 đều có đúng 1 lần

### 6.2 Kết quả test

```
✅ Test PASS: Không có mất dòng, trùng số hoặc nhảy số
  → Chứng minh Semaphore hoạt động đúng
  → Dữ liệu không bị ảnh hưởng bởi Race Condition
```

---

## 7. Compilation & Runtime

### 7.1 Biên dịch

```bash
make              # Biên dịch chương trình
make clean        # Xóa object files và binary
make build        # Clean và biên dịch lại
```

### 7.2 Chạy chương trình

```bash
make run          # Chạy chương trình và hiển thị kết quả
make test         # Chạy unit test
```

### 7.3 Flags biên dịch

```bash
gcc -Wall -Wextra -std=c99 -g -pthread -lpthread
 │    │      │      │   │   └─ Link pthread
 │    │      │      │   └──── Debug info
 │    │      │      └──────── C99 standard
 │    │      └─────────────── Extra warnings
 └──────────────────────────── All warnings
```

---

## 8. Kết luận

### Lợi ích của Semaphore

| Vấn đề | Lợi ích | Cơ chế |
|--------|---------|--------|
| Race Condition | Ngăn chặn truy cập đồng thời | Mutex (sem = 1) |
| Thứ tự công việc | Đảm bảo tuần tự | Turn-taking array |
| Data Consistency | Dữ liệu luôn nhất quán | Critical Section |
| Deadlock Prevention | Không xảy ra deadlock | Giải phóng đúng lúc |

### Một số điểm cần lưu ý

1. **Luôn `fflush()` sau `fprintf()`** để đảm bảo ghi ngay vào đĩa
2. **Luôn gọi `sem_destroy()`** trước khi thoát để tránh memory leak
3. **Kiểm tra lỗi của mọi system call** (`sem_wait()`, `sem_post()`, `pthread_create()`)
4. **Giữ Critical Section nhỏ nhất** để tối ưu hiệu suất
5. **Sử dụng Turn-taking semaphore array** khi cần đảm bảo thứ tự công việc

---

## 9. Tài liệu tham khảo

- POSIX Threads: `man pthreads`
- Semaphore: `man semaphore.h` hoặc `man sem_init`
- File I/O: `man fopen`, `man fprintf`

---

**Ngày tạo**: 2026-05-26
**Môn học**: Lập trình Nhân Linux - Chương 3: Semaphore
**Tác giả**: Lab Assignment
