# Các hàm dùng chung

Cả ba người cần đọc `TienIch.h/.cpp`. Đây là những hàm nhỏ được dùng lại để tránh viết nhiều cách kiểm tra khác nhau.

- `nhapChuoi`: dùng `getline` đọc cả dòng có dấu cách, bỏ khoảng trắng thừa hai đầu. Không có dòng mới thì báo EOF bằng ngoại lệ để thoát khỏi các menu lồng nhau.
- `nhapSo`: đọc một dòng, dùng `istringstream` thử lấy số nguyên. Nếu còn ký tự như `12abc` hoặc `3.5`, nếu vượt giới hạn, hoặc nếu không phải số thì yêu cầu nhập lại.
- `maHopLe`: kiểm tra mã không rỗng, tối đa 20 ký tự A-Z, 0-9, `_`, `-`.
- `chuoiHopLe`: kiểm tra độ dài byte, không toàn khoảng trắng và không có ký tự điều khiển.
- `ngayHopLe`: kiểm tra đúng 10 ký tự, đúng dấu `/`, đúng tháng và số ngày. Năm nhuận khi chia hết 400 hoặc chia hết 4 nhưng không chia hết 100.
- `khoaNgay`: sau khi ngày đã hợp lệ, chuyển thành số `yyyymmdd` để so sánh thời gian.
- `chuThuong`: chỉ đổi A-Z sang a-z để tìm tên không phân biệt chữ hoa thường ASCII.

`MAX_SO_LUONG`, `MAX_DOI_TUONG`, `MAX_DON_GIA`, `MAX_TONG_HD` là các hằng số dùng cùng một giới hạn cho giao diện, nghiệp vụ và file. Không tự tăng một giới hạn ở một module mà bỏ qua nguy cơ tràn tổng doanh thu trong module khác.
