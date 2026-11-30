# Đối chiếu yêu cầu đề 02

Kết quả rà soát: chương trình có đủ các nhóm chức năng trong đề. Cài đặt bằng C++, dùng danh sách liên kết đơn tự viết. Chương trình chưa phải bài nộp cuối cùng về thông tin cá nhân: nhóm cần điền bìa và đổi tên thư mục theo hướng dẫn của lớp.

Đã có giao diện cửa sổ Windows: mở `ChayChuongTrinh.bat`; tập trên bản sao bằng `ChayDemo.bat`. Xem `docs/HuongDanGiaoDien.md` để biết từng nút và kịch bản thi cho ba người. Các số menu dưới đây thuộc bản console; bản cửa sổ gọi cùng các hàm nghiệp vụ.

| Yêu cầu | Đã có trong chương trình | Chỗ kiểm tra |
|---|---|---|
| Một cấu trúc dữ liệu đã học | Danh sách liên kết đơn cho sản phẩm, hóa đơn và chi tiết | Các struct Node, head, next và các hàm thêm/xóa |
| Ít nhất hai đối tượng | Sản phẩm và hóa đơn | SanPham, HoaDon |
| Nhập, in, đọc, lưu | Có cho cả hai đối tượng và chi tiết | Hai menu nghiệp vụ; menu chính 4 và 5 |
| Thêm, sửa, xóa | Có cho sản phẩm và hóa đơn | Mục 3, 4, 5 của mỗi menu nghiệp vụ |
| Ít nhất hai tìm kiếm | Có bốn: mã SP, tên SP, mã HD, ngày bán | Mục 6, 7 của hai menu nghiệp vụ |
| Ít nhất bốn sắp xếp | Mã, tên, giá, tồn; hỗ trợ tăng và giảm | Menu sản phẩm 8 |
| Ít nhất bốn cực trị | Giá SP cao/thấp; tổng HD lớn/nhỏ | Menu thống kê 1 đến 4 |
| Ít nhất năm tổng, TB, đếm | Doanh thu, tồn, TB hóa đơn, số mã SP, số HD | Menu thống kê 5 |
| Ít nhất năm thống kê điều kiện | Tồn thấp, hết hàng, đoạn giá, HD trên ngưỡng, doanh thu theo ngày | Menu thống kê 6 đến 10 |
| Main gọi các chức năng | Menu chính và demo gọi lần lượt các nhóm | main.cpp và Demo.cpp |
| Báo cáo | Có bìa, mục lục, bài toán, CTDL, thuật toán, cài đặt, test, kết luận, tham khảo | output/documents |
| Phân công ba người | TV1 sản phẩm; TV2 hóa đơn; TV3 thống kê và tích hợp | HuongDan.md trong từng nghiệp vụ |

Đề yêu cầu một CTDL đã học; không bắt buộc phải dùng nhiều loại CTDL. Bốn yêu cầu sắp xếp được thực hiện theo bốn tiêu chí, dùng chung Selection Sort. Danh sách chi tiết là thành phần của hóa đơn; hai đối tượng chính vẫn là sản phẩm và hóa đơn.

Giá trị tồn trong file là tồn sau bán. Nạp lại không trừ thêm; sửa hóa đơn tính chênh lệch; xóa hóa đơn hoàn kho; giá cũ không đổi theo giá sản phẩm mới. Đây là các quy tắc cần giữ để bài đúng logic.

Kế hoạch gợi ý ba file dữ liệu. Bản cài đặt dùng một file văn bản chứa cả ba phần để lưu đồng bộ; từng nghiệp vụ vẫn tự đọc/ghi phần của mình. Giới hạn tìm/sắp tên theo chữ ASCII và các giới hạn số liệu được ghi rõ trong README.

# Cách đọc để dễ hiểu

1. Chạy chương trình để biết một thao tác nhận gì và in gì.
2. Mở file .h để xem dữ liệu của phần mình.
3. Trong .cpp, đọc theo thứ tự: tìm → thêm → sửa → xóa → thuật toán riêng → menu → file.
4. Vẽ ba node và lần theo head, next bằng tay. Với hóa đơn, tính thử `tồn mới = tồn hiện tại + lượng cũ - lượng mới`.
5. Chỗ chưa hiểu thì mở GiaiThichTungDong.html, chọn đúng nghiệp vụ và đối chiếu số dòng.

Phần cần trình bày chính là các thư mục C++ SanPham, HoaDon, ThongKe, ChuongTrinh và DungChung. Test...cpp là mã kiểm tra. Các script Python tạo tài liệu không thuộc phần thuật toán của bài tập.

Giao diện cũng chia theo nghiệp vụ, với `GiaoDienSanPham.cpp`, `GiaoDienHoaDon.cpp`, `GiaoDienThongKe.cpp` trong đúng thư mục của người phụ trách. `GiaoDien/` chứa cửa sổ chung, sự kiện, nút lưu/đọc và các hàm tạo control. Đây là phần bổ sung để demo trực quan. CTDL tự cài và Selection Sort vẫn nằm ở các file nghiệp vụ.

Lần rà soát này đã thay so sánh số bằng phép trừ hai biểu thức đúng/sai bằng if/else, tách rõ lượng cũ/mới khi tính kho, bỏ giá trị -2 dùng để điều khiển menu và tránh chuyển đổi lại cùng từ khóa/ngày trong mỗi lượt duyệt. Chức năng không được thêm rộng hơn đề.
