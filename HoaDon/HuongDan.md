# Phần quản lý hóa đơn

**Người phụ trách: TV2.** Đọc `HoaDon.h`, rồi `HoaDon.cpp`; xem giao diện `SanPham.h` để hiểu hàm tra kho. Chạy menu chính 2 và `build/KiemThu.exe HoaDon`. Mở `docs/GiaiThichTungDong.html`, lọc `HoaDon` để đối chiếu từng dòng.

## Mô hình dữ liệu

Danh sách hóa đơn gồm nhiều `NodeHoaDon`. Mỗi hóa đơn có `chiTiet` trỏ tới danh sách `NodeChiTiet` riêng. Ví dụ HD01 có SP01 và SP02: `HD01.chiTiet -> SP01 -> SP02 -> nullptr`. Danh sách chi tiết không dùng chung node với danh sách sản phẩm.

Chi tiết lưu lại tên và giá lúc bán. Ví dụ bán sữa giá 30000, sau đó sửa giá sản phẩm thành 35000, hóa đơn cũ vẫn tính theo 30000. Thành tiền được tính khi cần bằng `soLuong * donGia`; không lưu thêm một biến dễ bị lệch. Tổng hóa đơn có lưu và được kiểm tra lại bằng tổng các dòng.

## Giao diện hàm

| Hàm | Nhận gì | Làm gì và trả gì |
|---|---|---|
| `themDong` | Bản nháp, danh sách sản phẩm, mã, lượng, hóa đơn cũ nếu sửa | Thêm chi tiết vào nháp, chưa đụng đến kho |
| `hoaDonHopLe` | Hóa đơn, sản phẩm | Kiểm tra mã, ngày, chi tiết, tham chiếu và tổng tiền |
| `kiemTraKho` | Kho, hóa đơn cũ/mới | Kiểm tra mọi tồn dự kiến; là hàm nội bộ, chưa thay đổi gì |
| `capNhatKho` | Kho, hóa đơn cũ/mới | Áp dụng chênh lệch sau khi đã kiểm tra hết |
| `themHoaDon` | Danh sách hóa đơn, kho, nháp | Thành công thì trừ kho, nối hóa đơn và nhận quyền sở hữu chi tiết |
| `suaHoaDon` | Hai danh sách, mã cũ, nháp mới | Kiểm tra hết rồi thay hóa đơn, cập nhật chênh lệch kho |
| `xoaHoaDon` | Hai danh sách và mã | Hoàn kho, gỡ node, giải phóng chi tiết |
| `timHoaDon`, `timTheoNgay` | Danh sách và mã/ngày | Tìm mã hoặc in tất cả hóa đơn đúng ngày |
| `giaiPhongChiTiet`, `giaiPhongHoaDon` | Hóa đơn/danh sách | Dọn bộ nhớ, không phải nghiệp vụ hủy bán nên không hoàn kho |
| `docHoaDon`, `ghiHoaDon` | Luồng file, danh sách; khi đọc thêm sản phẩm | Đọc/ghi hóa đơn và chi tiết, không trừ kho lúc đọc |

## Ví dụ thêm sửa xóa

Kho hiện tại 8. Thêm hóa đơn bán 3 -> còn 5. Sửa hóa đơn đó thành bán 6: kho mới = 5 + 3 - 6 = 2. Sửa thành bán 9: 2 + 6 - 9 = -1 -> từ chối, vẫn giữ hóa đơn bán 6 và kho 2. Xóa hóa đơn bán 6 -> kho 2 + 6 = 8.

Công thức chung: **tồn mới = tồn hiện tại + lượng trong hóa đơn cũ - lượng trong hóa đơn mới**. Thêm thì lượng cũ bằng 0; xóa thì lượng mới bằng 0. Khi đổi sang sản phẩm khác phải hoàn hàng cũ và trừ hàng mới trong cùng một lần ghi nhận.

Nếu hóa đơn có 2 dòng, dòng đầu còn hàng mà dòng thứ hai hết hàng, phải từ chối cả hóa đơn. Vì vậy `kiemTraKho` và `capNhatKho` được tách riêng. Một vòng kiểm tra không tự ý trừ từng dòng.

## Quyền sở hữu con trỏ

Bản nháp sở hữu danh sách chi tiết mới tạo. Nếu thêm/sửa thành công, danh sách hóa đơn nhận các node đó; đặt `nhap.chiTiet = nullptr` để bản nháp không xóa nhầm. Nếu thất bại hoặc hủy, người gọi phải gọi `giaiPhongChiTiet(nhap)`. Không sao chép tùy ý một `HoaDon` rồi xóa cả hai bản vì con trỏ sẽ cùng trỏ một vùng nhớ.

Khi đọc file, không gọi `themHoaDon`, vì hàm đó trừ kho. Bộ nạp chỉ kiểm tra hóa đơn và dựng lại node; kho trong file đã là kho sau bán.

## Chuẩn bị thi

Vẽ danh sách lồng nhau -> tính 2 dòng tiền bằng tay -> chạy thêm HD04 -> sửa tăng và giảm -> thử hết hàng -> xóa để hoàn kho. Giải thích vì sao giữ giá cũ và vì sao kiểm tra toàn bộ trước khi sửa kho. Nội dung báo cáo: cấu trúc hóa đơn và chi tiết ở phần 2, thuật toán hóa đơn ở phần 3, code và test liên quan ở phần 4 và 5.
# Phần cửa sổ

`GiaoDienHoaDon.cpp` cũng thuộc người phụ trách hóa đơn. `banNhap` sở hữu danh sách chi tiết riêng. `chonHoaDon` chép từng node vào nháp; `xuLyHoaDon` thêm/bỏ dòng và gọi hàm ghi hóa đơn. Nút Thêm HD/Sửa HD mới cập nhật kho; chọn dòng và sửa nháp chưa cập nhật kho. `boNhapHoaDon` giải phóng các node nháp. Chi tiết thao tác và demo ở `docs/HuongDanGiaoDien.md`.
