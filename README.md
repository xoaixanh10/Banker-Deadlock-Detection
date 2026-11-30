# Banker & Deadlock Detection

Ứng dụng desktop Qt minh họa Banker Safety/Request, Deadlock Detection, Wait-for Graph và Recovery; có đọc CSV, xuất trace, kiểm thử và benchmark.

## Cấu trúc

- `Khung_code.cpp`: file duy nhất thay cho cặp `Khung_code.h` + file triển khai khung; chứa các struct chung và thuật toán M2/M3 (Banker, Deadlock Detection, Wait-for Edges, Recovery). Các file `.cpp` cần dùng `State` sẽ `#include "Khung_code.cpp"`. Các hàm được khai báo `inline`; CMake đánh dấu file này là `HEADER_FILE_ONLY`, vì vậy không biên dịch nó thành một translation unit riêng.
- `M5.cpp`: đọc CSV, xuất trace CSV, test suite và benchmark.
- `main.cpp`, `mainwindow.*`: giao diện desktop Qt.
- `tests/`: kiểm thử lõi, kiểm thử CSV và chạy test/benchmark M5.
- `data/input/`: dữ liệu CSV mẫu.
- `data/output/`: kết quả trace và kiểm thử CSV mẫu.
- `report/`: đặt báo cáo nhóm 8–12 trang tại đây.
- `demo/`: đặt video demo tại đây (nếu nộp qua Git).

## Build và chạy

Lưu ý: mở project bằng CMake/Qt Creator và build qua `CMakeLists.txt`. Không thêm `Khung_code.cpp` thành một file nguồn biên dịch độc lập ngoài cấu hình CMake, vì file này được include trực tiếp ở các module cần dùng struct chung.

Yêu cầu: C++17, CMake và Qt 5/6 Widgets để chạy GUI.

```bash
cmake -S . -B build -DBUILD_TESTING=ON
cmake --build build
ctest --test-dir build --output-on-failure
```

Chạy riêng test suite và benchmark M5:

```bash
./build/m5_console_runner
```

## Dữ liệu CSV

Có hai định dạng input vì hai chức năng đọc hiện tại dùng parser khác nhau:

1. `data/input/gui_sample_legacy.csv`: dùng nút nạp CSV trên giao diện; dòng đầu là `n,m`, tiếp theo là Allocation (n dòng), Max (n dòng), Request (n dòng), Available (1 dòng).
2. `data/input/m5_banker_safe.csv` và `m5_deadlock.csv`: dùng hàm `loadCsv()` của M5; dữ liệu chia thành các section `[Available]`, `[Max]`, `[Allocation]`, `[Request]`.

`data/output/` chứa CSV trace mẫu do `exportTraceCsv()` tạo và kết quả test mẫu. Trace có hai cột `Step,Description`.

## Test và hiệu năng

Test tự động gồm Banker Safe, Banker Unsafe, Deadlock Detection và Recovery. Benchmark hiện tại của M5 đo tại N=500, M=50; cần bổ sung thêm kích thước dữ liệu nếu giảng viên yêu cầu so sánh nhiều quy mô.

## Ghi chú

Thư mục `build/` là file sinh ra khi biên dịch, không đưa lên Git. Báo cáo chính thức nên là báo cáo nhóm 8–12 trang theo yêu cầu môn học; tài liệu giải thích code nội bộ không thay thế báo cáo này.
