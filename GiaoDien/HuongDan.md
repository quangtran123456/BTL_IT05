# Cửa sổ chính do người phụ trách tích hợp thực hiện

Đọc `GiaoDien.h` để biết hàm chung, sau đó đọc `GiaoDien.cpp` theo thứ tự:

1. `WinMain`: chọn file, đọc dữ liệu, tạo cửa sổ và ba trang; cuối cùng dọn node và font.
2. `taoO`, `taoNut`, `taoBang`: tạo các control Windows. `HWND` là mã nhận diện control.
3. `xuLyCuaSo`: nhận sự kiện. `WM_COMMAND` cho biết nút nào được bấm; `WM_NOTIFY` báo dòng bảng nào được chọn.
4. Mã nút 100–199 gọi trang Sản phẩm, 200–299 gọi Hóa đơn, 300–399 gọi Thống kê. Các hàm của từng trang ở thư mục nghiệp vụ tương ứng.
5. `luuFile` gọi lại `luuDuLieu`. `WM_CLOSE` hỏi lưu khi có thay đổi, cho phép hủy thoát.

`sangRong` và `sangUTF8` đổi giữa chuỗi Windows và chuỗi lưu trong C++. Không đổi thuật toán nghiệp vụ. `docSo` đọc toàn bộ chuỗi, kiểm tra giới hạn trước khi đổi sang int.

`KIEM_THU_GIAO_DIEN` chỉ có khi biên dịch bản test. Bản test tạo control và kiểm tra sự kiện trong `tests/TestGiaoDien.cpp`; không hiện cửa sổ, tự trả lời hộp hỏi và lấy lỗi vào chuỗi. Bản sử dụng bình thường không bật cờ này.

Hướng dẫn thao tác, lưu file và demo nhóm: `docs/HuongDanGiaoDien.md`. Phụ lục giải thích từng dòng: `docs/GiaiThichTungDong.html`, chọn GiaoDien. Tập trung giải thích được đường đi: nút → hàm trang → hàm nghiệp vụ → danh sách liên kết → cập nhật bảng.
