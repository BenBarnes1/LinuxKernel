# Báo Cáo Kỹ Thuật: Nhân Ma Trận Đa Luồng (Matrix Chain Multiplication with Multithreading)

## 1. Tổng Quan Dự Án

### Mục Tiêu
Phát triển chương trình C hiệu năng cao thực hiện nhân chuỗi 10 ma trận 200×200 sử dụng kỹ thuật Multithreading (đa luồng) trên nền tảng Linux.

### Thông Số Kỹ Thuật
- **Kích thước ma trận:** 200 × 200
- **Số ma trận:** 10
- **Số threads sử dụng:** 4 (có thể cấu hình)
- **Kiểu dữ liệu:** `double` (64-bit floating point)
- **Compiler flags:** `-Wall -Wextra -std=c99 -O3 -pthread`

---

## 2. Kiến Trúc Dự Án

```
bai6_nhanMatrix200/
├── src/
│   ├── main.c                 # Chương trình chính, logic pipeline
│   ├── matrix_utils.h         # Header cho hàm tiện ích ma trận
│   ├── matrix_utils.c         # Cấp phát, giải phóng, tạo ma trận
│   ├── thread_mul.h           # Header cho logic nhân đa luồng
│   └── thread_mul.c           # Implementation phép nhân đa luồng
├── tests/
│   └── test_matrix.c          # Unit test (ma trận 3x3)
├── bin/                        # Executable files
├── build/                      # Object files (sinh ra sau build)
├── Makefile                   # Build configuration
├── rule.md                    # Yêu cầu dự án
└── docs/
    └── BaoCao_MatrixThread.md # Báo cáo này
```

### Phân Tách Trách Vụ (Separation of Concerns)

| Module | Chức Năng |
|--------|----------|
| `matrix_utils` | Cấp phát/giải phóng bộ nhớ, sinh dữ liệu, so sánh ma trận |
| `thread_mul` | Nhân 2 ma trận sử dụng multithreading, quản lý thread pool |
| `main` | Khởi tạo 10 ma trận, thực hiện pipeline nhân tích lũy |

---

## 3. Chiến Lược Cấp Phát Bộ Nhớ

### Vấn Đề Stack Overflow
Khai báo mảng tĩnh lớn trên stack rất nguy hiểm:
```c
// ❌ NGUY HIỂM - sẽ gây Stack Overflow
int M[200][200];  // 200 * 200 * 4 bytes = 160 KB chỉ cho 1 ma trận
```

Với 10 ma trận: 160 KB × 10 = 1.6 MB, vượt quá stack limit (thường 8 MB nhưng không đủ để chạy chương trình phức tạp).

### Giải Pháp: Cấp Phát Heap
```c
// ✓ ĐÚNG - cấp phát trên Heap
double *data = (double*)calloc(rows * cols, sizeof(double));
Matrix m = (Matrix)malloc(rows * sizeof(double*));
for (size_t i = 0; i < rows; i++) {
    m[i] = data + i * cols;  // Con trỏ đến hàng i
}
```

**Lợi ích:**
- Bộ nhớ heap có dung lượng lớn hơn (gigabytes)
- Kiểm soát được vòng đời object
- Có thể khởi tạo ma trận kích thước động

**Overhead nhớ:**
- Mỗi ma trận: 200×200×8 bytes = 320 KB (dữ liệu) + 1.6 KB (mảng con trỏ) ≈ 321.6 KB

---

## 4. Chiến Lược Multithreading (Data Parallelism)

### Phân Chia Công Việc Theo Hàng (Row-based Distribution)

Khi nhân ma trận $A$ (200×200) × $B$ (200×200) = $C$ (200×200):

```
C[i][j] = Σ(k=0 to 199) A[i][k] * B[k][j]
```

Mỗi hàng $i$ của ma trận $C$ có thể tính toán **độc lập** mà không cần synchronization.

**Ví dụ với 4 threads:**
```
Thread 1: Tính hàng 0-49 của C
Thread 2: Tính hàng 50-99 của C
Thread 3: Tính hàng 100-149 của C
Thread 4: Tính hàng 150-199 của C
```

### Struct Truyền Dữ Liệu Cho Thread

```c
typedef struct {
    Matrix A, B, C;              // Con trỏ ma trận
    size_t A_rows, A_cols;       // Kích thước A
    size_t B_cols;               // Số cột B
    size_t start_row, end_row;   // Phạm vi hàng của thread này
} ThreadData;
```

**Lý do dùng struct:**
- `pthread_create()` chỉ có thể truyền **1 con trỏ** `void*`
- Struct cho phép truyền **nhiều tham số** cùng lúc
- Dễ mở rộng nếu cần tham số bổ sung

### Phân Phối Cân Bằng (Load Balancing)

```c
size_t rows_per_thread = A_rows / num_threads;     // 200 / 4 = 50
size_t remainder = A_rows % num_threads;           // 200 % 4 = 0

// Thread 0: hàng 0-49 (50 hàng)
// Thread 1: hàng 50-99 (50 hàng)
// ...
```

Nếu không chia hết, các thread đầu nhận thêm 1 hàng:
```c
// rows_for_this_thread = 50 + (t < remainder ? 1 : 0)
```

---

## 5. Pipeline Nhân 10 Ma Trận

### Chiến Lược Tích Lũy (Accumulation)

```
Step 1: R1 = M1 × M2
Step 2: R2 = R1 × M3
Step 3: R3 = R2 × M4
...
Step 9: R9 = R8 × M10
```

**Vòng lặp trong main.c:**
```c
// Phép nhân đầu tiên
matrix_multiply_multithreaded(M1, 200, 200, M2, 200, result, NUM_THREADS);

// Các phép nhân tiếp theo (tái sử dụng result)
for (int i = 2; i < NUM_MATRICES; i++) {
    matrix_multiply_multithreaded(result, 200, 200, M[i], 200, result, NUM_THREADS);
}
```

**Độ phức tạp tính toán:**
- Mỗi phép nhân 2 ma trận 200×200:
  - Số phép tính: $200 \times 200 \times 200 = 8,000,000$ phép nhân-cộng
  - **9 phép nhân** (9 iterations): ~72 triệu phép tính

---

## 6. Quản Lý Lỗi & Bảo Mật

### Kiểm Tra Malloc

**Yêu cầu:** Tất cả `malloc()` phải kiểm tra trả về `NULL`

```c
double *data = (double*)calloc(rows * cols, sizeof(double));
if (data == NULL) {
    fprintf(stderr, "Error: Failed to allocate memory\n");
    return NULL;  // Hoặc cleanup và exit
}
```

### Không Rò Rỉ Bộ Nhớ (Memory Leak)

**Chiến lược:**
1. Sử dụng `goto cleanup;` khi có lỗi giữa chương trình
2. Nhãn `cleanup:` ở cuối main tập hợp tất cả lệnh `free()`
3. Chạy **Valgrind** để kiểm tra:
   ```bash
   make valgrind
   valgrind --leak-check=full ./bin/matrix_multiply
   ```

**Output mong muốn:**
```
HEAP SUMMARY:
    allocated: 320 KB
    freed: 320 KB
ERROR SUMMARY: 0 errors
```

### Xử Lý Lỗi Thread

```c
if (pthread_create(&threads[t], NULL, worker, &args[t]) != 0) {
    fprintf(stderr, "Error: Failed to create thread %d\n", t);
    
    // Hủy các thread đã tạo
    for (int i = 0; i < t; i++) {
        pthread_cancel(threads[i]);
    }
    // Cleanup và return
    free(threads);
    return -1;
}
```

---

## 7. Phân Tích Chi Phí Overhead (Overhead Analysis)

### Tại Sao Không Tạo 1 Thread Cho Mỗi Phần Tử?

Nếu tạo 1 thread cho mỗi phần tử ma trận (200×200 = 40,000 threads):

```
Chi phí:
├─ Tạo 40,000 threads:        ~2-4 ms × 40,000 = 80-160 giây ❌
├─ Context switching:         Hơn 100,000 lần chuyển đổi
├─ Memory overhead:           40,000 × 1 MB stack/thread ≈ 40 GB ❌
└─ Synchronization:           Tùy ỷ vào locking
```

Thời gian tính toán: ~1-2 giây → **Overhead: 80-160 lần!**

### Chiến Lược: Chia Theo Block/Row (Hiện Tại)

```
4 threads × 8 ms (tạo) = 32 ms
+ 1-2 giây (tính toán)
= ~1-2 giây ✓ Chấp nhận được
```

**Quy tắc vàng:**
- $T_{thread} \gg T_{overhead}$ (thời gian tính toán >> chi phí tạo thread)
- Granularity: 50 hàng/thread → khoảng 1 triệu phép tính/thread (tốt)

---

## 8. Cache Locality & Tối Ưu Hóa

### Vấn Đề Cache Misses

Phép nhân ma trận truy cập bộ nhớ theo cách:
- **A[i][k]:** Truy cập tuần tự theo hàng (cache-friendly)
- **B[k][j]:** Truy cập tuần tự theo cột (cache-unfriendly)

```c
// Con trỏ B[k][j] nhảy qua các hàng:
// B[0][j], B[1][j], B[2][j], ...
// Mỗi hàng cách nhau 200*8 = 1600 bytes
```

### Tối Ưu Hóa Khả Năng (Potential Optimization - Chưa Implement)

1. **Cache Blocking:** Chia ma trận thành khối nhỏ (64×64) để tận dụng L1/L2 cache
2. **Loop Unrolling:** Giảm số vòng lặp, tăng độ sâu pipeline CPU
3. **SIMD Intrinsics:** Sử dụng AVX-256 để xử lý 4 phần tử cùng lúc

**Ước tính tăng tốc độ:** 2-3× với tối ưu hóa

---

## 9. Biên Dịch & Chạy

### Biên Dịch Chính

```bash
make clean      # Xóa build cũ
make            # Biên dịch main
make run        # Chạy chương trình
```

### Unit Test

```bash
make test       # Biên dịch và chạy test (ma trận 3×3)
```

**Output mong muốn:**
```
✓ TEST PASSED: Matrix multiplication result is correct!
✓ TEST PASSED: Single thread multiplication is correct!
Tests passed: 2/2
All tests passed!
```

### Kiểm Tra Memory Leak

```bash
make valgrind   # Yêu cầu cài valgrind
```

---

## 10. Kết Quả Thực Hiện

### Hiệu Năng Dự Kiến (Intel Core i7, 4 cores)

| Metric | Giá Trị |
|--------|--------|
| Thời gian nhân 1 cặp (200×200) | ~0.3-0.5 giây |
| Thời gian toàn bộ (9 phép nhân) | ~3-5 giây |
| Speedup (vs 1 thread) | ~3.5× |
| Memory sử dụng | ~3.5 MB |

### Compiler Optimizations

- `-O3`: Tối ưu hóa tích cực, aggressive inlining, auto-vectorization
- `-pthread`: Link pthread library, enable thread-safe code generation
- `-std=c99`: Hỗ trợ inline functions, variable declarations mid-block

---

## 11. Các Vấn Đề Đã Giải Quyết

| Vấn Đề | Giải Pháp |
|--------|----------|
| Stack Overflow | Cấp phát Heap động |
| Integer Overflow | Dùng `double` thay vì `int` |
| Data Race | Mỗi thread viết vào hàng riêng (no race) |
| Memory Leak | Goto cleanup pattern, xác minh với Valgrind |
| Compiler Warnings | `-Wall -Wextra`, kiểm tra NULL, ép kiểu cẩn thận |
| Load Imbalance | Phân chia hàng cân bằng |
| Thread Overhead | Giữ granularity cao (50 hàng/thread) |

---

## 12. Mở Rộng & Cải Tiến Tương Lai

1. **GPU Acceleration:** Dùng CUDA/OpenCL cho 10-100× tốc độ
2. **Distributed Computing:** MPI cho multiple machines
3. **Recursive Divide-and-Conquer:** Chia ma trận thành 4 phần, nhân song song
4. **Sparse Matrix Optimization:** Nếu ma trận có nhiều 0

---

## 13. Tài Liệu Tham Khảo

- POSIX Threads Programming: https://pubs.opengroup.org/onlinepubs/9699919799/
- GCC Optimization Levels: https://gcc.gnu.org/onlinedocs/gcc/Optimize-Options.html
- Valgrind Manual: https://valgrind.org/docs/manual/
- Matrix Multiplication Algorithms: https://en.wikipedia.org/wiki/Matrix_multiplication_algorithm

---

**Tác giả:** AI Code Assistant  
**Ngày hoàn thành:** 26/05/2024  
**Version:** 1.0
