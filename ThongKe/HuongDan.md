# Phần thống kê

**Người phụ trách: TV3**, đồng thời làm phần `ChuongTrinh`. Đọc `ThongKe.h/.cpp`; chạy menu chính 3 và `build/KiemThu.exe ThongKe`. Phụ lục từng dòng: `docs/GiaiThichTungDong.html`, lọc `ThongKe`.

## Đủ các nhóm chức năng

| Nhóm | Các yêu cầu cụ thể |
|---|---|
| 4 cực trị | Sản phẩm giá cao nhất; thấp nhất; hóa đơn lớn nhất; nhỏ nhất |
| 5 tổng, trung bình, đếm | Tổng doanh thu; tổng tồn; trung bình hóa đơn; đếm mã sản phẩm; đếm hóa đơn |
| 5 thống kê có điều kiện | Tồn < ngưỡng; tồn = 0; giá trong đoạn; hóa đơn > ngưỡng; doanh thu trong đoạn ngày |

`demSanPham` và `demHoaDon` đặt trong module sở hữu dữ liệu, được TV3 gọi lại để không viết trùng. Số mã sản phẩm là số mặt hàng, không phải số nhóm `loai`.

## Cách các hàm hoạt động

Tổng: đặt `tong = 0`, duyệt từ `head`, cộng giá trị ở mỗi node rồi trả tổng. Ví dụ doanh thu mẫu: 80000 + 60000 + 10000 = 150000. Tồn: 8 + 4 + 20 + 0 + 3 + 10 = 45. Đếm: mỗi node tăng `n` thêm 1. Trung bình: ép tổng sang `double`, chia 3 được 50000; nếu không có hóa đơn thì trả 0 để không chia cho 0.

Cực trị: không khởi tạo nhỏ nhất bằng 0 vì mọi giá đều dương. Lấy giá trị ở node đầu làm mốc, duyệt tìm cực trị, rồi duyệt lần nữa để in **mọi phần tử bằng cực trị**. SP04 và SP06 cùng thấp nhất 10000 đều phải được in. Hai lượt duyệt vẫn là O(n).

Điều kiện: chỉ in/cộng khi đạt điều kiện. Giá [10000,25000] lấy cả hai biên nên gồm SP02, SP03, SP04, SP06. Hóa đơn > 60000 chỉ có HD01; HD02 bằng 60000 không được lấy. Tồn < 5 gồm SP02, SP04, SP05. Hết hàng chỉ SP04.

Ngày: chuỗi `dd/mm/yyyy` không thể so sánh trực tiếp theo thứ tự chữ. Chuyển `02/11/2026` thành số 20261102 rồi so sánh. Kiểm tra ngày có thật và đầu đoạn không sau cuối đoạn trước khi duyệt. Doanh thu đúng ngày 02/11/2026 là 60000 + 10000 = 70000.

## Điều cần nói khi thi

O(n) nghĩa là duyệt một lần theo số node; hai lần là O(2n), vẫn viết O(n). Không cần sắp xếp để tìm cực trị vì duyệt trực tiếp đơn giản và ít bước hơn. Các hàm thống kê không thay đổi danh sách. `const` nhắc người đọc rằng hàm chỉ đọc dữ liệu theo quy ước; con trỏ bên trong cấu trúc vẫn cần được dùng cẩn thận.

Nội dung báo cáo phụ trách: Input/Output thống kê, thuật toán thống kê, menu, tích hợp, kiểm thử tổng thể, tổng hợp báo cáo, kết luận và tham khảo. Không trình bày toàn bộ nghiệp vụ hóa đơn thay TV2; chỉ giải thích giao diện gọi sang module đó.
# Phần cửa sổ

`GiaoDienThongKe.cpp` thuộc người phụ trách thống kê. `xuLyThongKe` đọc hai ô tham số, kiểm tra số/ngày, gọi hàm có sẵn trong `ThongKe.cpp`. Truyền `ostringstream` qua tham số `out` để lấy nội dung thành chuỗi đưa lên cửa sổ, không viết lại thuật toán tính. Cửa sổ chung và file ở `GiaoDien/` do người phụ trách tích hợp thực hiện. Hướng dẫn ở `docs/HuongDanGiaoDien.md`.
