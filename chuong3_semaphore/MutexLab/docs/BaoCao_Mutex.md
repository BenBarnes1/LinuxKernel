# BÁO CÁO LAB MUTEX

## 1. Khái niệm Mutex

Mutex (Mutual Exclusion) là cơ chế đồng bộ dùng để tránh nhiều thread truy cập cùng lúc vào tài nguyên dùng chung.

Trong bài lab này, tài nguyên dùng chung là file `shared_output.txt`.

Nếu không dùng Mutex:
- Các thread có thể ghi đè dữ liệu lên nhau
- Nội dung file bị lỗi hoặc mất dữ liệu
- Xuất hiện Race Condition

---

## 2. Tại sao phải dùng Wrapper Function

Hàm wrapper:
```c
safe_write_to_file(...)