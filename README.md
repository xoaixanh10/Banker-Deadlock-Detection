# Banker & Deadlock Detection

Đây là chương trình mô phỏng một số thuật toán quản lý tài nguyên trong hệ điều hành. Chương trình được viết bằng C++ và sử dụng Qt để làm giao diện.

## 1. Chức năng chính

- **Banker Safety:** Kiểm tra hệ thống có đang ở trạng thái an toàn hay không.
- **Banker Request:** Kiểm tra một yêu cầu tài nguyên có thể được chấp nhận không.
- **Deadlock Detection:** Phát hiện các tiến trình đang bị deadlock.
- **Recovery:** Mô phỏng kết thúc một tiến trình và thu hồi tài nguyên.
- **CSV:** Đọc dữ liệu mẫu và xuất nhật ký ra file CSV.
- **Benchmark:** Đo thời gian chạy Banker Safety và Deadlock Detection.

## 2. Cách chạy chương trình

Cần có C++17, CMake và Qt Widgets.

Có thể mở file `CMakeLists.txt` bằng Qt Creator, chọn bộ Kit phù hợp rồi Configure, Build và Run.

Nếu dùng terminal trên Windows, mở tại thư mục project và chạy:

```powershell
cmake -S . -B build -DBUILD_TESTING=OFF
cmake --build build --config Release
```

Nếu máy chưa cài Qt Widgets, chương trình giao diện sẽ không build được.

## 3. Dữ liệu CSV

Trong thư mục `data/input` có các file CSV mẫu.

- `gui_sample_legacy.csv`: Dùng với nút nạp CSV trên giao diện. Dòng đầu tiên ghi số tiến trình và số loại tài nguyên (`n,m`), sau đó là các bảng Allocation, Max, Request và Available.
- `m5_banker_safe.csv` và `m5_deadlock.csv`: Dùng cho hàm `loadCsv()` trong M5. Các file này được chia thành các phần `[Available]`, `[Max]`, `[Allocation]` và `[Request]`.

Hai cách đọc CSV hiện dùng định dạng khác nhau nên cần chọn đúng file cho chức năng tương ứng.

## 4. Benchmark M5

Hàm `runBenchmark()` trong `M5.cpp` tự tạo dữ liệu gồm 500 tiến trình và 50 loại tài nguyên, sau đó đo thời gian chạy của Banker Safety và Deadlock Detection. Mỗi thuật toán được đo một lần trong một lần gọi hàm.

Kết quả được in ra màn hình console. File CSV kết quả trong `data/output` là dữ liệu lưu mẫu, không tự thay đổi khi chạy chương trình.