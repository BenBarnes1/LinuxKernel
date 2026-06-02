# Dự Án: Thư Viện Tính Toán Math Utils (Shared Library)

## 📋 Mục Đích

Dự án này thực hiện một bài lab hoàn chỉnh trên Ubuntu/Linux để:

1. **Viết thư viện C** đơn giản với các hàm tính toán toán học
2. **Build thành Shared Library** (.so - Shared Object)
3. **Viết chương trình C** sử dụng thư viện này
4. **Tự động hóa** việc biên dịch, cài đặt với Makefile
5. **Kiểm tra chất lượng code** với unit test, Valgrind, AddressSanitizer
6. **Tạo tài liệu** hướng dẫn chi tiết

---

## 🏗️ Cấu Trúc Dự Án

```
lab1/
├── Makefile                 # Tệp tự động hóa biên dịch
├── README.md               # Tài liệu này
├── include/
│   └── math_utils.h        # Header file thư viện
├── src/
│   ├── math_utils.c        # Implementation thư viện
│   └── main.c              # Chương trình chính
├── test/
│   └── test_math_utils.c   # Unit test
├── lib/                    # Thư mục chứa .so (tự động tạo)
└── bin/                    # Thư mục chứa executable (tự động tạo)
```

---

## 📚 Chi Tiết Các Thành Phần

### 1. **include/math_utils.h** - Header File

- Định nghĩa interface của thư viện
- Các hàm được export:
  - `add(double a, double b)` - Cộng
  - `subtract(double a, double b)` - Trừ
  - `multiply(double a, double b)` - Nhân
  - `divide(double a, double b)` - Chia (kiểm tra chia cho 0)
  - `square(double a)` - Bình phương
  - `absolute(double a)` - Giá trị tuyệt đối
  - `is_even(int n)` - Kiểm tra số chẵn
  - `factorial(int n)` - Tính giai thừa

### 2. **src/math_utils.c** - Implementation

**Tính năng bảo mật:**
- ✓ Kiểm tra NULL pointer
- ✓ Kiểm tra NaN và Inf
- ✓ Kiểm tra chia cho 0
- ✓ Kiểm tra tràn số (overflow) khi tính giai thừa
- ✓ Xử lý lỗi với thông báo rõ ràng

**Tuân thủ tiêu chuẩn:**
- ✓ C11 standard
- ✓ Kiến trúc 64-bit
- ✓ Lập trình phòng chống lỗi

### 3. **src/main.c** - Chương Trình Chính

- Menu tương tác cho người dùng
- 8 lựa chọn tính toán khác nhau
- Đọc đầu vào an toàn với `strtod()` và `strtol()`
- Kiểm tra NULL pointer trong tất cả hàm

**Tính năng:**
- Menu đẹp với Unicode box drawing
- Đầu vào an toàn từ người dùng
- Xử lý lỗi toàn diện

### 4. **test/test_math_utils.c** - Unit Test

**Số lượng test:** 25+ test cases

**Các macro test:**
- `ASSERT_EQUAL(expected, actual, tolerance)` - So sánh float
- `ASSERT_INT_EQUAL(expected, actual)` - So sánh int
- `ASSERT_TRUE(condition)` - Kiểm tra điều kiện

**Test coverage:**
- ✓ Phép cộng: 3 test (dương, âm, hỗn hợp)
- ✓ Phép trừ: 2 test
- ✓ Phép nhân: 3 test (bao gồm với 0)
- ✓ Phép chia: 3 test (bao gồm chia cho 0)
- ✓ Bình phương: 3 test (dương, âm, 0)
- ✓ Giá trị tuyệt đối: 3 test
- ✓ Kiểm tra chẵn/lẻ: 3 test (dương, lẻ, âm)
- ✓ Giai thừa: 5 test (bao gồm -1)

---

## 🚀 Hướng Dẫn Sử Dụng

### **Bước 1: Biên Dịch**

```bash
cd /home/nenhoang/LapTrinhNhanLinux/lab1
make
```

**Kết quả:**
- Tạo `lib/libmath_utils.so` (shared library)
- Tạo `bin/math_app` (chương trình chính)
- Tạo `bin/test_math_utils` (chương trình test)
- Chạy unit test tự động

### **Bước 2: Chạy Unit Test**

```bash
make test
```

**Kết quả mong đợi:**
```
╔════════════════════════════════════════════════════════╗
║      UNIT TEST - THƯƠNG VIỆN MATH_UTILS               ║
║      Tuân thủ chuẩn C11                                ║
╚════════════════════════════════════════════════════════╝

=== Test hàm add ===
✓ Test: 2 + 3 = 5
✓ Test: 5 + (-4) = 1
✓ Test: -3 + (-4) = -7

[... các test khác ...]

╔════════════════════════════════════════════════════════╗
║                  KẾT QUẢ TEST                         ║
╠════════════════════════════════════════════════════════╣
║  Tổng số test thành công: 25
║  Tổng số test thất bại:   0
║  Tổng số test:            25
║  Trạng thái: ✓ TẤT CẢ TEST THÀNH CÔNG
╚════════════════════════════════════════════════════════╝
```

### **Bước 3: Chạy Chương Trình Chính**

```bash
make run
```

Sau khi chạy, bạn sẽ thấy menu:

```
╔═══════════════════════════════════════════════════╗
║           CHƯƠNG TRÌNH TÍNH TOÁN MATH            ║
║      Sử dụng thư viện math_utils (Shared)        ║
╠═══════════════════════════════════════════════════╣
║  1. Cộng hai số                                  ║
║  2. Trừ hai số                                   ║
│  3. Nhân hai số                                  ║
│  4. Chia hai số                                  ║
│  5. Bình phương một số                           ║
│  6. Giá trị tuyệt đối                            ║
│  7. Kiểm tra số chẵn/lẻ                          ║
│  8. Tính giai thừa                               ║
│  0. Thoát                                        ║
╚═══════════════════════════════════════════════════╝
Nhập lựa chọn của bạn (0-8):
```

**Ví dụ:**
```
Nhập lựa chọn của bạn (0-8): 1

--- Phép Cộng ---
Nhập số thứ nhất: 10.5
Nhập số thứ hai: 20.3
Kết quả: 10.50 + 20.30 = 30.80
```

---

## 🔍 Kiểm Tra Lỗi và Bộ Nhớ

### **A. Sử Dụng Valgrind (Kiểm Tra Rò Rỉ Bộ Nhớ)**

#### Cài đặt Valgrind:
```bash
sudo apt-get install valgrind
```

#### Chạy Valgrind qua Makefile:
```bash
make valgrind
```

#### Chạy Valgrind trực tiếp:
```bash
LD_LIBRARY_PATH=./lib:$LD_LIBRARY_PATH valgrind \
  --leak-check=full \
  --show-leak-kinds=all \
  --track-origins=yes \
  --verbose \
  ./bin/test_math_utils
```

#### Giải thích các tham số:
- `--leak-check=full` - Kiểm tra rò rỉ bộ nhớ đầy đủ
- `--show-leak-kinds=all` - Hiển thị tất cả loại rò rỉ
- `--track-origins=yes` - Theo dõi gốc rỉ bộ nhớ
- `--verbose` - Hiển thị chi tiết

#### Kết quả mong đợi:
```
==12345== HEAP SUMMARY:
==12345==     in use at exit: 0 bytes in 0 blocks
==12345==   total heap alloc: 0 bytes in 0 blocks
==12345==   total heap free: 0 bytes in 0 blocks
==12345==   total allocs: 0
==12345== All heap blocks were freed -- no leaks possible.
==12345== ERROR SUMMARY: 0 errors from 0 contexts
```

### **B. Sử Dụng AddressSanitizer (Kiểm Tra Lỗi Bộ Nhớ)**

#### Cài đặt:
Thường đã có sẵn nếu cài gcc

#### Chạy test với AddressSanitizer qua Makefile:
```bash
make test_asan
```

#### Chạy AddressSanitizer trực tiếp:
```bash
LD_LIBRARY_PATH=./lib:$LD_LIBRARY_PATH \
  ./bin/test_math_utils_asan
```

#### Tham số AddressSanitizer trong Makefile:
```
-fsanitize=address         # Phát hiện lỗi truy cập bộ nhớ
-fsanitize=undefined       # Phát hiện undefined behavior
-g -O1                     # Debug symbols + optimization
```

#### Kết quả mong đợi:
```
=================================================================
==12345==ERROR: AddressSanitizer: DEADLYSIGNAL on unknown address 0x0 (pc 0x0 T0)
...
```

Nếu không có lỗi, sẽ in ra kết quả test bình thường.

---

## 🔧 Cài Đặt Thư Viện Vào Hệ Thống

### **Cài Đặt:**
```bash
make install
```

Lệnh này sẽ:
1. Copy `libmath_utils.so` vào `/usr/lib/`
2. Chạy `ldconfig` để cập nhật cache

### **Gỡ Cài Đặt:**
```bash
make uninstall
```

### **Sử Dụng Thư Viện Đã Cài Đặt Trong Dự Án Khác:**

```c
#include <math_utils.h>

int main() {
    double result = add(5.0, 3.0);
    printf("5 + 3 = %f\n", result);
    return 0;
}
```

Biên dịch:
```bash
gcc main.c -o main -lmath_utils -lm
./main
```

---

## 📊 Các Lệnh Make Sẵn Có

| Lệnh | Mô Tả |
|------|-------|
| `make` | Build & chạy test (mặc định) |
| `make build` | Chỉ build thư viện và chương trình |
| `make test` | Chạy unit test |
| `make test_asan` | Test với AddressSanitizer |
| `make valgrind` | Kiểm tra rò rỉ bộ nhớ với Valgrind |
| `make run` | Chạy chương trình tương tác |
| `make install` | Cài đặt .so vào /usr/lib |
| `make uninstall` | Gỡ cài đặt từ /usr/lib |
| `make clean` | Xóa các tệp được tạo |
| `make help` | Hiển thị trợ giúp |

---

## 🔐 Tính Năng Bảo Mật

### **1. Kiểm Tra Null Pointer**
```c
if (prompt == NULL) {
    fprintf(stderr, "Lỗi: prompt là NULL\n");
    return 0.0;
}
```

### **2. Kiểm Tra NaN và Inf**
```c
if (isnan(a) || isinf(a)) {
    fprintf(stderr, "Lỗi: Đầu vào không hợp lệ\n");
    return NAN;
}
```

### **3. Kiểm Tra Chia Cho 0**
```c
if (fabs(b) < EPSILON) {
    fprintf(stderr, "Lỗi: Chia cho 0\n");
    return NAN;
}
```

### **4. Xử Lý Đầu Vào An Toàn**
```c
double value = strtod(buffer, &endptr);
if (endptr == buffer) {
    fprintf(stderr, "Lỗi: Đầu vào không hợp lệ\n");
    return 0.0;
}
```

### **5. Kiểm Tra Tràn Số**
```c
if (result > LLONG_MAX / i) {
    fprintf(stderr, "Lỗi: Tràn số khi tính giai thừa\n");
    return -1;
}
```

---

## 📝 Tuân Thủ Chuẩn C11

Dự án tuân thủ chuẩn C11 với:
- ✓ Sử dụng `-std=c11` trong CFLAGS
- ✓ Tất cả các tệp compile thành công mà không có cảnh báo
- ✓ Không sử dụng các tính năng chỉ dành cho C99 trở về trước
- ✓ Hỗ trợ các kiểu dữ liệu C11

---

## 🎯 Kết Quả Mong Đợi

### **Build:**
```
✓ Shared library được tạo: ./lib/libmath_utils.so
✓ Chương trình chính được tạo: ./bin/math_app
✓ Chương trình test được tạo: ./bin/test_math_utils
✓ Build hoàn tất thành công!
```

### **Test:**
```
Tổng số test thành công: 25
Tổng số test thất bại:   0
Trạng thái: ✓ TẤT CẢ TEST THÀNH CÔNG
```

### **Valgrind:**
```
All heap blocks were freed -- no leaks possible.
ERROR SUMMARY: 0 errors from 0 contexts
```

### **AddressSanitizer:**
```
Không có lỗi phát hiện
Tất cả test thành công
```

---

## 🚨 Khắc Phục Sự Cố

### **Lỗi 1: "error: undefined reference to `add'"**
**Nguyên nhân:** Không tìm thấy shared library
**Cách khắc phục:**
```bash
make clean
make
export LD_LIBRARY_PATH=./lib:$LD_LIBRARY_PATH
```

### **Lỗi 2: "Permission denied" khi make install**
**Nguyên nhân:** Không có quyền ghi vào /usr/lib
**Cách khắc phục:**
```bash
sudo make install
```

### **Lỗi 3: Valgrind không cài đặt**
**Cách khắc phục:**
```bash
sudo apt-get install valgrind
```

### **Lỗi 4: gcc không hỗ trợ C11**
**Cách khắc phục:**
```bash
sudo apt-get install gcc
# Hoặc cập nhật gcc
sudo apt-get update
sudo apt-get upgrade gcc
```

---

## 📖 Tài Liệu Tham Khảo

### Chuẩn C11:
- https://en.cppreference.com/w/c/11

### Valgrind:
- http://valgrind.org/
- `man valgrind` - Manual page trong terminal

### AddressSanitizer:
- https://github.com/google/sanitizers
- https://clang.llvm.org/docs/AddressSanitizer/

### Shared Libraries trong Linux:
- https://tldp.org/HOWTO/Program-Library-HOWTO/

---

## 👨‍💻 Tác Giả

**Lab được tạo cho mục đích học tập về:**
- Lập trình C an toàn
- Shared libraries trong Linux
- Makefile automation
- Unit testing
- Memory leak detection
- Security best practices

---

## 📄 License

Dự án này được cấp phép dưới GNU General Public License v3.0

---

## 🎉 Kết Luận

Dự án này cung cấp một ví dụ hoàn chỉnh về:
1. ✓ Viết thư viện C chuyên nghiệp
2. ✓ Build thành shared library (.so)
3. ✓ Lập trình an toàn với kiểm tra lỗi
4. ✓ Unit testing toàn diện
5. ✓ Tự động hóa với Makefile
6. ✓ Kiểm tra bộ nhớ với Valgrind
7. ✓ Phát hiện lỗi với AddressSanitizer
8. ✓ Tạo tài liệu chi tiết

**Chúc bạn học tập vui vẻ! 🚀**
