# Banker & Deadlock Detection

Đồ án mô phỏng các thuật toán quản lý cấp phát tài nguyên trong hệ điều hành bằng C++ và giao diện desktop Qt. Chương trình hỗ trợ kiểm tra trạng thái an toàn bằng Banker, xử lý yêu cầu tài nguyên, phát hiện Deadlock, xây dựng danh sách cạnh Wait-for và mô phỏng phục hồi bằng cách kết thúc một tiến trình.

## 1. Chức năng chính

- **Banker Safety:** Tính ma trận `Need = Max - Allocation`, sau đó sử dụng `Work` và `Finish` để tìm chuỗi an toàn.
- **Banker Request:** Kiểm tra yêu cầu tài nguyên của một tiến trình so với `Need` và `Available`, sau đó kiểm tra trạng thái giả lập sau cấp phát.
- **Deadlock Detection:** Dùng `Available`, `Allocation` và `Request` để xác định các tiến trình không thể hoàn thành.
- **Wait-for Edges:** Tạo danh sách cạnh `Pi -> Pj` khi `Pi` đang yêu cầu tài nguyên mà `Pj` đang giữ.
- **Recovery:** Mô phỏng kết thúc một tiến trình và trả lại các tài nguyên tiến trình đó đang giữ.
- **CSV:** Có hàm đọc CSV theo định dạng section và hàm xuất nhật ký thuật toán ra CSV.
- **M5 Benchmark:** Đo thời gian thực thi của Banker Safety và Deadlock Detection trên bộ dữ liệu giả lập có `N = 500` tiến trình và `M = 50` loại tài nguyên.

## 2. Biên dịch và chạy giao diện

Mở terminal tại thư mục gốc của project, nơi có file `CMakeLists.txt`.

### Windows (PowerShell)

```powershell
cmake -S . -B build -DBUILD_TESTING=OFF
cmake --build build --config Release
```

Nếu dùng Qt Creator:

1. Chọn **File → Open File or Project**.
2. Mở file `CMakeLists.txt` trong thư mục project.
3. Chọn Kit Qt 5/Qt 6 có module Widgets và compiler tương ứng.
4. Configure project, sau đó Build và Run target `BankerDeadlockGUI`.

Nếu Qt Widgets chưa được cài đặt hoặc CMake không tìm thấy Qt, CMake sẽ bỏ qua target giao diện. Khi đó chỉ có thể build phần thư viện lõi; chưa thể chạy ứng dụng desktop.

## 3. Dữ liệu CSV đầu vào

Project hiện có hai định dạng CSV khác nhau. Cần chọn đúng định dạng tương ứng với chức năng đọc dữ liệu.

## 4. Các hàm M5

- `loadCsv(fileName, state, error)`: Đọc file CSV dạng section, kiểm tra số hàng/cột rồi nạp dữ liệu vào `State`.
- `exportTraceCsv(fileName, trace)`: Ghi nhật ký các bước thực thi ra CSV với hai cột `Step` và `Description`.
- `runTests()`: Chạy bốn ca kiểm thử được cài đặt bên trong M5: Banker ở trạng thái an toàn, Banker ở trạng thái không an toàn, phát hiện Deadlock và Recovery.
- `runBenchmark()`: Tạo dữ liệu giả lập `N = 500`, `M = 50`, sau đó đo thời gian chạy Banker Safety và Deadlock Detection.

Trong phiên bản repository hiện tại, các hàm `runTests()` và `runBenchmark()` được cài đặt trong `M5.cpp` nhưng chưa có target runner riêng trong CMake và chưa được gọi trực tiếp từ giao diện Qt. Muốn thực thi riêng hai hàm này, cần bổ sung một chương trình runner console có hàm `main()` gọi `runTests()` và/hoặc `runBenchmark()`.

## 5. Kết quả CSV mẫu

- `data/output/banker_safety_trace.csv`: Ví dụ nhật ký các bước tìm chuỗi an toàn.
- `data/output/sample_test_results.csv`: Bảng ví dụ Expected/Actual/Status của các tình huống kiểm thử.

Đây là các file kết quả mẫu được lưu trong repository; chúng không tự động được cập nhật mỗi khi chạy ứng dụng.

## 6. Giới hạn cần lưu ý

- Chức năng Banker Request hiện kiểm tra yêu cầu trên bản sao trạng thái để quyết định chấp nhận/từ chối; chưa cập nhật trạng thái Allocation và Available trở lại bảng giao diện sau khi chấp nhận.
- Wait-for Edges hiện tạo danh sách cạnh quan hệ chờ; giao diện chưa có phần vẽ đồ thị trực quan.
- Nút nạp CSV trên giao diện và hàm `loadCsv()` trong M5 sử dụng hai định dạng CSV khác nhau như mô tả ở Mục 5.
- Benchmark M5 sử dụng dữ liệu giả lập cố định `N = 500`, `M = 50`; mỗi thuật toán được đo một lần trong một lần gọi `runBenchmark()`.
- Gói repository hiện tại chưa kèm thư mục `tests/`; xem lưu ý tại Mục 4 trước khi bật `BUILD_TESTING`.