# Phần quản lý sản phẩm

**Người phụ trách: TV1.** Đọc `SanPham.h`, rồi `SanPham.cpp`. Chạy menu chính 1 và kiểm thử bằng `build/KiemThu.exe SanPham`. Phụ lục từng dòng: `docs/GiaiThichTungDong.html`, lọc `SanPham`.

## Cần hiểu trước

`SanPham` là một phiếu ghi mã, tên, loại, đơn vị, giá và tồn. `NodeSanPham` là hộp chứa phiếu đó cùng địa chỉ hộp tiếp theo. `head` trỏ hộp đầu tiên; `nullptr` là chưa có hộp. `p = p->next` nghĩa là bước sang hộp tiếp theo.

Ví dụ: `head -> SP01 -> SP02 -> nullptr`. Muốn tìm SP02: xem SP01 chưa đúng, bước tiếp, thấy SP02 thì trả địa chỉ node. Không tìm thấy thì trả `nullptr`.

## Các hàm cần trình bày

| Hàm | Đầu vào | Đầu ra hoặc thay đổi |
|---|---|---|
| `timSanPham` | Danh sách, mã | Địa chỉ node tìm được hoặc `nullptr` |
| `demSanPham` | Danh sách | Số mã, không phải tổng số lượng hàng |
| `sanPhamHopLe` | Một sản phẩm | Đúng/sai theo mã, chuỗi, giá, tồn |
| `themSanPham` | Danh sách, sản phẩm, chuỗi lỗi | Kiểm tra rồi nối node vào cuối; lỗi thì không thêm |
| `suaSanPham` | Danh sách, hóa đơn, mã cũ, dữ liệu mới | Đổi thông tin nếu hợp lệ; cấm đổi mã đã bán |
| `xoaSanPham` | Danh sách, hóa đơn, mã | Nối node trước với node sau, rồi `delete` |
| `timTheoTen` | Danh sách, một phần tên | In các kết quả và trả số lượng tìm được |
| `sapXepSanPham` | Danh sách, tiêu chí 1..4, tăng/giảm | Đổi dữ liệu giữa các node theo thứ tự |
| `giaiPhongSanPham` | Danh sách | Xóa hết node và đưa `head` về rỗng |
| `docSanPham`, `ghiSanPham` | Luồng file và danh sách | Đọc/ghi khối SANPHAM, chuỗi có dấu cách dùng `quoted` |

## Thuật toán cần nhớ

Thêm cuối: kiểm tra hợp lệ và trùng mã -> tạo node -> nếu danh sách rỗng thì đặt `head` -> ngược lại tìm node cuối -> nối `next` vào node mới. Tìm kiếm và thêm cuối tốn O(n).

Xóa: dùng `p` để tìm node cần xóa, `truoc` nhớ node trước. Nếu xóa đầu thì đổi `head`; nếu xóa giữa/cuối thì đổi `truoc->next`. Chỉ `delete p` sau khi đã nối lại danh sách. O(n), chưa tính bước kiểm tra hóa đơn tham chiếu.

Selection Sort: với mỗi vị trí `p`, tìm node `chon` có giá trị nhỏ nhất trong đoạn chưa sắp, rồi đổi hai biến `data`. Lặp đến cuối. Không dùng thư viện sắp xếp. Có 4 tiêu chí: mã, tên, đơn giá, tồn kho; cùng giá trị thì phụ theo mã. O(n²), bộ nhớ phụ O(1). Thuật toán dễ trình bày và phù hợp quy mô bài tập; không khẳng định nhanh nhất cho dữ liệu lớn.

Ví dụ giá: `[30000, 10000, 20000]` -> lượt 1 chọn 10000 đổi lên đầu -> `[10000, 30000, 20000]` -> lượt 2 chọn 20000 -> `[10000, 20000, 30000]`.

## Phối hợp và câu hỏi bảo vệ

TV2 gọi `timSanPham` để tra giá và sửa tồn; TV3 duyệt danh sách để thống kê. Sau khi sắp xếp, phải tìm lại theo mã; không giữ con trỏ node cũ để suy ra một sản phẩm cố định vì `data` đã được đổi.

TV1 sở hữu luôn `docSanPham` và `ghiSanPham`. TV3 mở file và truyền luồng vào hai hàm này. Hàm đọc chỉ làm việc trên danh sách tạm do TV3 tạo; nếu sai, TV3 giải phóng danh sách tạm và giữ dữ liệu đang dùng.

Vì sao không xóa mã đã bán? Chi tiết hóa đơn còn tham chiếu mã đó. Vì sao không dùng `vector`? Bài này cần tự thể hiện thao tác danh sách liên kết đã học. Vì sao không đổi liên kết khi sắp? Đổi `data` đơn giản hơn; vẫn giữ được tất cả node và kết quả đúng.

Khi thi: vẽ 3 node -> chạy tìm mã -> thêm SP07 -> sửa SP07 -> xóa SP07 -> chạy 4 tiêu chí sắp xếp -> giải thích một vòng lặp của thuật toán. Nội dung báo cáo phụ trách: phần 1, cấu trúc sản phẩm trong phần 2, thuật toán và test sản phẩm trong phần 3 đến 5.
# Phần cửa sổ

`GiaoDienSanPham.cpp` cũng thuộc người phụ trách sản phẩm. Đọc `taoTrangSanPham` để biết vị trí nút/ô, `xuLySanPham` để biết nút gọi hàm nào, `napBangSanPham` để thấy cách duyệt node đưa lên bảng. `chonSanPham` lấy mã dòng đã chọn rồi điền ô nhập. Thuật toán CRUD và Selection Sort vẫn nằm trong `SanPham.cpp`. Chi tiết chạy và demo ở `docs/HuongDanGiaoDien.md`.
