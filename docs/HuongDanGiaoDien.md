# Chạy và demo giao diện cửa sổ

Ứng dụng C++ trên Windows có ba trang Sản phẩm, Hóa đơn, Thống kê. Các nút gọi hàm trong `SanPham.cpp`, `HoaDon.cpp`, `ThongKe.cpp`; dữ liệu vẫn nằm trong danh sách liên kết đơn tự viết. Bảng trên màn hình chỉ hiển thị dữ liệu, không thay thế danh sách liên kết.

## Mở từ Visual Studio Code

Mở Terminal tại thư mục gốc rồi chạy:

```powershell
powershell -ExecutionPolicy Bypass -File .\build.ps1 -Test
.\build\SieuThiGiaoDien.exe
```

Hoặc bấm đúp `ChayChuongTrinh.bat`. Cần Windows với g++ C++17 hoặc Visual Studio C++ Build Tools để biên dịch; bản ZIP có sẵn tệp chạy. Không cần Qt, trình duyệt hay máy chủ. Sau khi sửa code, đóng cửa sổ rồi biên dịch lại. Lỗi LNK1104/LNK1168 thường do tệp EXE đang chạy.

Để tập demo trên bản sao, bấm đúp `ChayDemo.bat`. Lần đầu script sao chép dữ liệu vào `build/demo-gui/SieuThi.txt`; các lần sau giữ dữ liệu đã tập. Muốn bắt đầu lại, đóng ứng dụng rồi sao chép `data/SieuThi.txt` đè lên bản tập này. Đường dẫn file đang dùng luôn hiện ở đầu cửa sổ.

Nếu chạy bản biên dịch bằng CMake trong thư mục khác, truyền đường dẫn dữ liệu cụ thể. Chỉ mở một chương trình trên một file tại một thời điểm. Console vẫn chạy bằng `ChayConsole.bat` hoặc `.\build\SieuThi.exe`; hai bản dùng chung nghiệp vụ và định dạng file.

## Trang Sản phẩm do người phụ trách sản phẩm trình bày

1. Bấm **Nhập mới** để làm trống ô bên phải. Điền mã, tên, loại, đơn vị, giá nguyên đồng và tồn kho rồi bấm **Thêm**. Mã phải viết hoa, không trùng.
2. Bấm một dòng trong bảng. Dữ liệu hiện bên phải. Thay thông tin rồi bấm **Sửa đã chọn**. Không đổi mã của sản phẩm đã có trong hóa đơn.
3. Chọn dòng rồi bấm **Xóa đã chọn** và xác nhận. Sản phẩm đã có hóa đơn sẽ bị từ chối xóa.
4. Chọn tìm theo mã hoặc tên, nhập từ khóa và bấm **Tìm**. Mã so sánh đúng toàn bộ; tên tìm theo phần chuỗi. Bấm **Hiện tất cả** để bỏ lọc.
5. Chọn một trong bốn tiêu chí mã, tên, giá, tồn; chọn tăng/giảm rồi bấm **Sắp xếp**. Hàm Selection Sort sắp trên danh sách liên kết, sau đó mới cập nhật bảng.

Tên tiếng Việt được lưu bằng UTF-8. Tìm tên chỉ bỏ phân biệt hoa thường với chữ ASCII; dấu phải gõ đúng. Giá từ 1 đến 1.000.000.000; tồn từ 0 đến 1.000.000. Nhập số không dùng dấu chấm phân cách hàng nghìn.

## Trang Hóa đơn do người phụ trách hóa đơn trình bày

1. Bấm **Nhập mới**, điền mã hóa đơn và ngày `dd/mm/yyyy`. Ngày ban đầu lấy từ máy tính.
2. Chọn sản phẩm trong hộp, nhập số lượng rồi bấm **Thêm dòng hàng**. Bảng chi tiết hiện tên, giá, lượng và thành tiền. Một sản phẩm chỉ xuất hiện một dòng.
3. Muốn đổi số lượng, chọn dòng trong bảng chi tiết, bấm **Bỏ dòng đã chọn**, rồi thêm lại với số mới. Các thao tác này chỉ sửa bản nháp, chưa trừ kho.
4. Bấm **Thêm HD** để kiểm tra toàn bộ rồi ghi hóa đơn và trừ kho. Không đủ hàng hoặc ngày sai thì cả hóa đơn chưa được ghi. Bản nháp được giữ để sửa.
5. Muốn sửa hóa đơn cũ, chọn dòng trong bảng bên trái. Bảng bên phải là bản sao độc lập. Thay ngày hoặc các dòng hàng rồi bấm **Sửa HD**. Tồn mới = tồn hiện tại + lượng cũ − lượng mới. Sản phẩm đã có trong hóa đơn giữ giá bán cũ.
6. Bấm **Hủy HD và hoàn kho** để xóa hóa đơn đang xem và trả hàng về kho, sau khi xác nhận. Đây là hủy giao dịch, không chỉ xóa hình trên bảng.
7. Tìm theo mã hóa đơn hoặc ngày bán ở bên trái. Bấm **Hiện tất cả** để bỏ lọc. Chọn hóa đơn để xem chi tiết.

Khi đổi hóa đơn đang xem hoặc đóng cửa sổ, chương trình hỏi trước nếu có bản nháp thay đổi. Nút **Lưu dữ liệu** chỉ lưu hóa đơn đã bấm Thêm HD hoặc Sửa HD, không ghi bản nháp.

## Trang Thống kê và lưu file do người phụ trách thống kê trình bày

Chọn nội dung trong hộp rồi bấm **Xem kết quả**:

| Nội dung | Ô A | Ô B |
|---|---|---|
| Tổng hợp năm giá trị | Bỏ trống | Bỏ trống |
| Bốn cực trị hoặc hết hàng | Bỏ trống | Bỏ trống |
| Tồn dưới ngưỡng | Ngưỡng tồn | Bỏ trống |
| Giá trong khoảng | Giá thấp | Giá cao |
| Hóa đơn lớn hơn ngưỡng | Ngưỡng tiền | Bỏ trống |
| Doanh thu theo ngày | Ngày bắt đầu | Ngày kết thúc |

Khoảng lấy cả hai đầu. Dưới/lớn hơn ngưỡng không lấy giá trị bằng ngưỡng. Cực trị in đủ các trường hợp đồng hạng. Danh sách rỗng trả kết quả an toàn. Kết quả tính từ dữ liệu hiện có trong bộ nhớ; vì vậy phản ánh cả thao tác hợp lệ chưa lưu file.

**Lưu dữ liệu** ghi sản phẩm và hóa đơn cùng nhau. Dấu `*` trên tiêu đề báo thay đổi chưa lưu. **Đọc lại file** hỏi xác nhận rồi mới bỏ thay đổi và bản nháp; file lỗi không thay dữ liệu đang dùng. Đóng cửa sổ có lựa chọn lưu, bỏ lưu hoặc hủy thoát. Không mở đồng thời console và cửa sổ trên cùng file.

## Chia code để ba người bảo vệ

| Phụ trách | Code nghiệp vụ | Code cửa sổ cần hiểu |
|---|---|---|
| Sản phẩm | `SanPham/SanPham.h`, `SanPham.cpp` | `SanPham/GiaoDienSanPham.cpp` |
| Hóa đơn | `HoaDon/HoaDon.h`, `HoaDon.cpp` | `HoaDon/GiaoDienHoaDon.cpp` |
| Thống kê và tích hợp | `ThongKe/ThongKe.cpp`, `ChuongTrinh/LuuTru.cpp` | `ThongKe/GiaoDienThongKe.cpp`, `GiaoDien/GiaoDien.h`, `GiaoDien.cpp` |

`GiaoDien.cpp` tạo cửa sổ và các hàm dùng chung. Windows gửi mã nút qua `WM_COMMAND`; chương trình gọi `xuLySanPham`, `xuLyHoaDon` hoặc `xuLyThongKe`. `WM_NOTIFY` báo dòng bảng vừa chọn. `HWND` là mã nhận diện một ô/bảng/nút. Không cần học thuộc mọi hằng số Windows, nhưng phải hiểu nút nào gọi hàm nào và dữ liệu thay đổi ở đâu. Phụ lục HTML giải thích từng dòng, lọc theo thư mục của mình.

`std::ostream& out` là nơi nhận kết quả in. Mặc định là `std::cout` cho console; cửa sổ truyền `std::ostringstream` để lấy kết quả thành chuỗi rồi đưa vào ô hiển thị. Cách này dùng chung thuật toán thống kê, không viết thêm một bản tính riêng.

## Kịch bản thi khoảng mười phút

1. Mở `ChayDemo.bat`, kiểm tra đường dẫn bản tập. Giới thiệu hai đối tượng và `head`, `data`, `next`.
2. Người phụ trách sản phẩm thêm `SP07`, `Keo`, `Thuc pham`, `Goi`, giá `5000`, tồn `10`. Tìm SP07; chọn sắp xếp giá tăng/giảm. Mở code giải thích một lượt Selection Sort.
3. Người phụ trách hóa đơn lập `HD07`, ngày `30/11/2026`, SP07 lượng `3`. Tổng `15000`; quay lại trang Sản phẩm thấy tồn `7`.
4. Chọn HD07, bỏ dòng SP07 rồi thêm lượng `5`, bấm Sửa HD. Tổng `25000`, tồn `5`. Hủy HD07 thì tồn về `10`. Giải thích công thức đổi kho và bản nháp.
5. Người phụ trách thống kê chạy năm số tổng hợp và bốn cực trị. Chạy giá `10000` đến `25000`; chạy doanh thu `02/11/2026` đến cùng ngày, kỳ vọng `70000` với dữ liệu mẫu.
6. Thử số lượng vượt kho hoặc ngày `31/02/2026`, chỉ ra thông báo lỗi và dữ liệu chưa thay đổi. Sau đó lưu file, đóng và mở lại bản tập để kiểm tra.

Đây là trình tự tập lại, cần đối chiếu với file đang dùng. Nếu trước đó đã sửa dữ liệu mẫu thì kết quả tổng hợp có thể khác. Báo cáo vẫn là **một báo cáo chung của nhóm**, kèm phân công và các ảnh chạy thật.
