# BÁO CÁO LAB CHI TIẾT: GIAO TIẾP LIÊN TIẾN TRÌNH (IPC) BẰNG SHARED MEMORY VÀ SIGNAL
**(Tài liệu Hướng dẫn Chuyên sâu & Phân tích Luồng Hệ thống)**

---

## 1. Bảng Từ vựng & Viết tắt (Dành cho người mới)

| Thuật ngữ / Viết tắt | Tên đầy đủ tiếng Anh | Giải thích bản chất (Hiểu đơn giản) |
| :--- | :--- | :--- |
| **IPC** | Inter-Process Communication | Cơ chế giúp 2 chương trình (tiến trình) đang chạy độc lập có thể nói chuyện, gửi dữ liệu cho nhau. |
| **SHM** | Shared Memory | Bộ nhớ chia sẻ. Giống như một "Google Doc" dùng chung, cả 2 tiến trình đều có thể vào đọc/viết trực tiếp lên đó. |
| **PID** | Process ID | Số CMT/CCCD của một chương trình. Hệ điều hành Linux quản lý các chương trình bằng con số này. |
| **Signal** | System Signal | Tín hiệu ngắt. Giống như tin nhắn SMS hoặc tiếng chuông báo thức gửi đến một PID để bắt nó làm gì đó. |
| **SIGUSR1** | User-Defined Signal 1 | Một loại "chuông báo thức" rỗng, hệ điều hành cho phép lập trình viên tự quy định ý nghĩa của nó. |
| **SIGINT** | Interrupt Signal | Tín hiệu ngắt bắt buộc, thường được sinh ra khi bạn bấm `Ctrl+C` trên bàn phím. |
| **Deadlock** | - | Trạng thái "đứng hình" (treo) khi tiến trình chờ đợi một tài nguyên mà mãi mãi không được cấp phát. |
| **Busy Waiting** | - | Vòng lặp vô hạn `while(1)` liên tục hỏi "Có data chưa?". Cách này làm CPU chạy 100% cực kỳ nóng máy và tốn pin. |

---

## 2. Lý thuyết nền tảng (Tại sao lại dùng kiến trúc này?)

### 2.1. Nỗi đau của hệ điều hành: Sự cô lập (Isolation)
Mặc định trên Linux, mỗi chương trình (Client và Server) chạy trong một "căn phòng ảo" khóa kín (Virtual Memory) để bảo mật. Server không thể thò tay sang RAM của Client để lấy dữ liệu được. 
👉 **Giải pháp:** Phải nhờ Hệ điều hành (Kernel) trích ra một vùng RAM vật lý chung, sau đó "đục lỗ" nối vùng RAM đó vào cả 2 căn phòng. Đó chính là **Shared Memory**. Tốc độ đọc/ghi lúc này nhanh bằng tốc độ RAM gốc (tính bằng nano-giây), nhanh nhất trong các loại IPC.

### 2.2. Vấn đề đồng bộ: Khi nào thì biết có dữ liệu?
Khi Client chép Tên và Tuổi vào Shared Memory, làm sao Server biết để lấy ra?
* **Cách ngu ngốc (Busy Waiting):** Server cứ mỗi nano-giây lại nhìn vào vùng nhớ xem có thay đổi không. Hậu quả: CPU lúc nào cũng load 100%, quạt tản nhiệt quay vù vù dù chẳng làm gì nặng.
* **Cách thông minh (Sleep & Wakeup):** Server đi ngủ (`pause()`), CPU lúc này tốn 0%. Khi Client ghi xong dữ liệu, Client sẽ gọi hàm `kill()` bắn tín hiệu `SIGUSR1` thẳng vào mặt Server. Server giật mình tỉnh dậy, đọc dữ liệu, ghi file log, rồi lại đi ngủ tiếp.

### 2.3. Quy tắc sinh tử: Async-Signal-Safety
Khi Server đang ngủ hoặc đang làm dở việc mà bị "đánh thức" bởi Signal, nó sẽ tạm dừng mọi việc để nhảy vào hàm ngắt (Signal Handler). 
**LUẬT THÉP:** Trong hàm ngắt, bạn **TUYỆT ĐỐI KHÔNG ĐƯỢC** dùng các hàm xử lý chuỗi hay file phức tạp như `printf`, `fopen`, `fprintf`, `malloc`.
* **Tại sao?** Vì các hàm đó có dùng cơ chế "khóa" (Lock) bên trong. Lỡ Server đang gọi `printf` dở, bị Signal cắt ngang, hàm ngắt lại gọi `printf` tiếp 👉 Chương trình sẽ bị khóa vĩnh viễn (Deadlock).
* **Giải pháp chuẩn Kỹ sư hệ thống:** Trong hàm ngắt, chỉ thay đổi đúng 1 biến cờ (công tắc) kiểu `volatile sig_atomic_t`. Mọi việc nặng nhọc (ghi file, in console) phải vứt ra ngoài vòng lặp `main` để làm.

---

## 3. "Giải ngố" các hàm hệ thống (System Calls)

Thay vì học vẹt, hãy hiểu HĐH làm gì qua các hàm này:

1. **`shm_open("/signal_shm_data", ...)`:** Xin HĐH một cái tên file ảo trên RAM. Trên Linux, nó sẽ thực sự tạo ra một file nằm ở thư mục `/dev/shm/signal_shm_data`.
2. **`ftruncate(fd, size)`:** Khi mới tạo, file ảo này có kích thước = 0 bytes. Hàm này giống như việc "kéo giãn" không gian bộ nhớ cho đủ chứa struct C của chúng ta.
3. **`mmap(...)`:** Memory Map. Biến cái file ảo kia thành một con trỏ (`struct *`) trong code C để ta thao tác như biến bình thường.
4. **`sigaction(...)`:** Khai báo với HĐH rằng: "Này HĐH, nếu có ai gửi tín hiệu SIGUSR1 đến, hãy chạy hàm `sigusr1_handler` cho tao nhé".
5. **`kill(pid, SIGUSR1)`:** Từ "kill" ở đây hay làm newbie nhầm lẫn là "giết". Trong Unix cổ, gửi tín hiệu thường dùng để giết tiến trình, nên nó mang tên `kill`. Nhưng bản chất nó chỉ là hàm "Gửi Tín Hiệu".
6. **`pause()`:** Lệnh thôi miên tiến trình. Bấm nút "tạm dừng" cho đến khi có bất kỳ Signal nào bay tới.

---

## 4. Kịch bản chạy thực tế (Execution Flow)

Hãy tưởng tượng Server là **Bác bảo vệ**, Client là **Người đưa thư**, và Shared Memory là **Cái bảng tin**.

**[Giai đoạn 1: Chuẩn bị]**
* Bác bảo vệ (Server) đi làm, mua một cái bảng tin (Tạo `shm_create`).
* Bác dán số điện thoại (PID) của mình lên góc bảng tin (`shared_mem->server_pid = getpid()`).
* Bác bảo vệ đeo tai nghe, ngả lưng ra ghế ngủ (`pause()`).

**[Giai đoạn 2: Người đưa thư đến]**
* Người đưa thư (Client) chạy lên, nhìn vào bảng tin để lấy số điện thoại bác bảo vệ (`target_pid`).
* Người đưa thư hỏi bạn (User) xem cần gửi Tên gì, Tuổi bao nhiêu qua màn hình console.
* Lấy được tên tuổi, người đưa thư lấy bút viết lên bảng tin (Chép dữ liệu vào Shared Memory).

**[Giai đoạn 3: Cuộc gọi đánh thức (The Flashbang)]**
* Viết xong, người đưa thư lấy điện thoại gọi vào số của bác bảo vệ (`kill(target_pid, SIGUSR1)`).
* Bác bảo vệ giật mình, hệ thống nhảy vào hàm ngắt `sigusr1_handler`. Bác chỉ kịp bấm đúng 1 cái công tắc là `awake = 1` rồi thoát hàm ngắt.

**[Giai đoạn 4: Xử lý và ghi Log]**
* Hàm `pause()` bị phá vỡ, vòng lặp `while` tiếp tục chạy. 
* Bác bảo vệ thấy công tắc `awake == 1` và có dữ liệu mới. Bác lôi sổ ra, mở file `server_log.txt` bằng hàm `fopen()`, nắn nót ghi bằng `fprintf()`.
* Ghi xong, bác đóng sổ (`fclose()`), gạt công tắc `awake = 0` và lại ngả lưng ngủ tiếp (`pause()`).

**[Giai đoạn 5: Kết thúc ca trực]**
* Khi bạn nhấn `Ctrl+C` tại Server (Tín hiệu `SIGINT`), bác bảo vệ bị gọi dậy lần cuối.
* Cờ `running = 0` được bật. Vòng lặp `while` bị phá vỡ.
* Bác bảo vệ thực hiện hàm `cleanup()`: gỡ bảng tin xuống (`shm_unlink`), dọn dẹp sạch sẽ trả lại mặt bằng cho công ty (RAM cho hệ điều hành) rồi đi về (`exit(EXIT_SUCCESS)`).

---

## 5. Đánh giá ưu nhược điểm kiến trúc

* **Ưu điểm cực mạnh:** Tối ưu tài nguyên tuyệt đối. Server ngủ khi không có việc, CPU được giải phóng hoàn toàn (so với Polling/Busy Waiting). Ghi log an toàn không sợ crash hệ thống.
* **Nhược điểm (Edge Case):** Nếu có 2 Client kết nối vào cùng lúc, Client 1 vừa viết Tên lên bảng, chưa kịp điền Tuổi và gửi tín hiệu, thì Client 2 nhảy vào xóa mịa cái Tên đó viết Tên mới. Đây gọi là **Race Condition** (Tranh chấp dữ liệu).
👉 *Để giải quyết nhược điểm này trong thực tế, HĐH Linux cung cấp cơ chế **Semaphore** hoặc **Mutex** để tạo ra một cái "Khóa". Ai đang viết lên bảng thì người kia phải xếp hàng chờ.*
