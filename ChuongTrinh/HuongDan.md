# Phần chương trình chính và lưu trữ

**Người phụ trách: TV3**, cùng phần `ThongKe`. `main.cpp` ghép các nghiệp vụ; `LuuTru.cpp` đọc/ghi; `Demo.cpp` gọi lần lượt chức năng trên danh sách riêng. `TestLuuTru.cpp` kiểm thử file. Chạy `build/KiemThu.exe LuuTru`, `build/SieuThi.exe --demo`.

## Luồng main

1. Tạo hai danh sách rỗng và chọn file dữ liệu.
2. Nếu file có sẵn thì đọc; nếu file hỏng thì báo và dừng; nếu chưa có thì bắt đầu rỗng.
3. In menu, đọc lựa chọn, gọi đúng menu nghiệp vụ.
4. Lưu khi người dùng chọn 4; lựa chọn 0 lưu thành công rồi thoát.
5. Cuối chương trình giải phóng hóa đơn và chi tiết trước, rồi giải phóng sản phẩm.

EOF là kết thúc đầu vào, ví dụ file nhập hết dòng. Nếu xảy ra giữa hóa đơn thì bản nháp bị bỏ, các nghiệp vụ đã hoàn thành vẫn được lưu. Menu 5 yêu cầu nhập `DOC` vì đọc lại sẽ bỏ các thay đổi chưa lưu.

## Định dạng lưu

```text
SIEUTHI 1
SANPHAM so_san_pham
"ma" "ten" "loai" "don_vi" don_gia ton_hien_tai
HOADON so_hoa_don
"ma_hd" "dd/mm/yyyy" tong_tien so_dong
"ma_sp" "ten_luc_ban" gia_luc_ban so_luong
END
```

Mỗi dòng hóa đơn đi liền với đủ số dòng chi tiết của nó. `std::quoted` ghi/đọc chuỗi có dấu cách, dấu nháy hoặc dấu gạch chéo ngược. Phần 1 sau `SIEUTHI` là phiên bản định dạng.

Đọc: dựng danh sách tạm -> kiểm tra đủ mã, ngày, liên kết, số lượng, giá, tổng và `END` -> nếu hợp lệ mới thay hai danh sách đang dùng. Nếu file sai thì dọn danh sách tạm, giữ nguyên dữ liệu hiện tại. Không trừ tồn khi nạp.

TV3 điều phối file chung, gọi `docSanPham`/`ghiSanPham` của TV1 và `docHoaDon`/`ghiHoaDon` của TV2. Nhờ đó từng nghiệp vụ có đủ code đọc/ghi trong thư mục chủ quản.

Lưu: kiểm tra dữ liệu -> ghi tất cả vào file `.tmp` -> đóng và kiểm tra lỗi ghi -> thay file chính trong cùng thư mục. Gộp các phần vào một file giúp tránh lưu được sản phẩm mà không lưu được hóa đơn. Trên Windows, `MoveFileExW` thay file cũ; trên hệ khác dùng `filesystem::rename`. Đây là bước hệ thống riêng, không thay thế danh sách liên kết đã học. Chương trình chưa hỗ trợ nhiều tiến trình mở cùng file hoặc bảo đảm mọi tình huống mất điện.

## Phối hợp

Không đặt nghiệp vụ sản phẩm hay hóa đơn vào `main`. Chỉ gọi menu và hàm công khai ở `.h`. Không dùng số lượng tồn trong file làm tồn đầu kỳ rồi trừ lại toàn bộ hóa đơn. Test sao lưu ra `build/`; demo có dữ liệu riêng, không bán hàng thật vào file đang mở.

Khi thi: giải thích thứ tự khởi động -> thao tác -> lưu -> dọn bộ nhớ; chạy minh họa đủ thang điểm; mở file để chỉ từng khối; chạy test lỗi file và chứng minh dữ liệu cũ không bị mất.
