# Bài tập lớn IT05 đề 02

Chương trình C++ quản lý bán hàng siêu thị, dùng **danh sách liên kết đơn tự cài đặt** cho sản phẩm, hóa đơn và chi tiết hóa đơn. Code dùng `struct`, hàm và vòng lặp; không dùng `vector`, `list`, `map` hay `std::sort` thay cho cấu trúc và thuật toán cần học.

Code dùng định dạng thống nhất: thụt 4 dấu cách, dấu `{` và `}` nằm riêng dòng, mỗi câu lệnh một dòng, có dòng trống giữa các hàm. File `.clang-format` lưu quy tắc này để IDE có thể định dạng lại cùng kiểu.

## Chạy giao diện cửa sổ trên Windows

Mở PowerShell **tại thư mục chứa README này**:

```powershell
powershell -ExecutionPolicy Bypass -File .\build.ps1 -Test
.\build\SieuThiGiaoDien.exe
```

Bấm đúp **ChayChuongTrinh.bat** để mở cửa sổ có ba trang **Sản phẩm, Hóa đơn, Thống kê**. Có bảng, ô nhập và nút thao tác; không cần cài thư viện giao diện ngoài. Bấm **ChayDemo.bat** để tập trên bản sao dữ liệu trong `build/demo-gui/SieuThi.txt`.

Đọc [hướng dẫn cửa sổ và kịch bản thi cho ba người](docs/HuongDanGiaoDien.md). **Đóng ứng dụng trước khi biên dịch lại** để tránh lỗi file EXE đang được sử dụng. Console vẫn mở bằng `ChayConsole.bat` hoặc `.\build\SieuThi.exe`.

Cần g++ hỗ trợ C++17 hoặc Visual Studio có bộ công cụ C++. Script tự chọn bộ biên dịch đã cài. Nếu PowerShell chặn script, chạy riêng lần này:

```powershell
powershell -ExecutionPolicy Bypass -File .\build.ps1 -Test
```

## Chia phần khi thi

| Người | Thư mục code chính | Phần trình bày |
|---|---|---|
| TV1 | `SanPham/` | Node sản phẩm, thêm/sửa/xóa, 2 tìm kiếm, 4 tiêu chí Selection Sort |
| TV2 | `HoaDon/` | Node hóa đơn và chi tiết, thêm/sửa/xóa, 2 tìm kiếm, tiền và tồn kho |
| TV3 | `ThongKe/`, `ChuongTrinh/` | 4 cực trị, 5 tổng/trung bình/đếm, 5 thống kê điều kiện, menu, file và tích hợp |
| Cùng đọc | `DungChung/` | Nhập an toàn, mã hợp lệ, ngày nhuận và các giới hạn |

Giao diện cũng chia theo nghiệp vụ: `SanPham/GiaoDienSanPham.cpp`, `HoaDon/GiaoDienHoaDon.cpp`, `ThongKe/GiaoDienThongKe.cpp`. `GiaoDien/` chứa cửa sổ chính và các hàm tạo ô, nút, bảng; TV3 tích hợp. Mỗi trang gọi lại các hàm xử lý cũ, dữ liệu chính vẫn là danh sách liên kết đơn.

Mỗi nghiệp vụ có `.h`, `.cpp`, file `Test...cpp` và `HuongDan.md` riêng. Giữ cả dự án khi chạy vì hóa đơn cần tra sản phẩm; chia phần **theo người phụ trách**, không chép ba phiên bản dữ liệu khác nhau.

## Tài liệu đọc theo thứ tự

Đọc nhanh [bản đối chiếu yêu cầu và cách học từng phần](docs/RaSoatYeuCau.md) trước nếu chưa quen code.

1. `output/documents/HuongDanChayVaKiemThu.docx`: biên dịch, thao tác menu, dữ liệu, Input/Output và kết quả test thực tế.
2. `output/documents/DacTaVaPhanCong.docx`: từ vựng cơ bản, đầu vào/đầu ra, trách nhiệm từng người và kịch bản bảo vệ.
3. `docs/GiaiThichTungDong.html`: mở bằng trình duyệt; có mã và lời giải thích **mọi dòng** của toàn bộ `.h/.cpp`, kể cả bộ test; lọc theo nghiệp vụ hoặc tìm từ khóa.
4. `output/documents/BaoCao_BTL_De02_Nhom3.docx`: báo cáo theo bìa, bố cục 6 phần của mẫu, kèm mục lục, kết luận, tham khảo và ảnh kết quả chạy.

**Chỉ có một báo cáo BTL chung cho cả nhóm.** Hai tài liệu Word còn lại là đặc tả và hướng dẫn kiểm thử dùng chung; `HuongDan.md` trong mỗi thư mục dành cho người phụ trách phần đó.

Quy cách hiện tại: A4, lề trái 3 cm, phải 2 cm, trên và dưới 2 cm. Bìa và mục lục tách riêng; nội dung các mục nối tiếp để giảm khoảng trắng. Lề trái dành chỗ đóng gáy. Nếu lớp có quy định riêng, dùng quy định của lớp.

Điền họ tên, mã sinh viên, lớp, giảng viên, logo nếu cần; sắp tên thành viên theo yêu cầu bìa. Giữ vai trò TV1/TV2/TV3 đúng người thực hiện. Khi nộp đổi tên thư mục thành `CTDL-BTL-02-HoTenSinhVien` theo quy định đề, hoặc theo hướng dẫn nộp nhóm của giảng viên.

## Kiểm thử và minh họa

```powershell
.\build.ps1 -Test
.\build\SieuThiGiaoDien.exe
.\build\KiemThu.exe SanPham
.\build\KiemThu.exe HoaDon
.\build\KiemThu.exe ThongKe
.\build\KiemThu.exe LuuTru
.\build\SieuThi.exe --demo
```

Kiểm thử menu: `python tools/kiem_thu_console.py` bằng Python 3, sau khi biên dịch. Các test dùng bản sao ở `build/`, không sửa dữ liệu mẫu. Bản ghi lần kiểm tra bàn giao nằm trong `docs/KetQuaTuDong.tsv`, `docs/KetQuaConsole.json`, `docs/KetQuaBienDichVaTest.txt`, `docs/KetQuaDemo.txt`.

`-Test` còn chạy `KiemThuGiaoDien.exe`: tạo các control Windows thật nhưng không mở cửa sổ, gửi sự kiện nút và kiểm tra dữ liệu/bảng sau thao tác. Xem từng ca ở `docs/KetQuaGiaoDien.tsv`. Trong bản test, hộp xác nhận tự đồng ý và thông báo lỗi ghi vào chuỗi để kiểm tra; bản chạy thường vẫn hỏi và hiện lỗi. Bộ này không thay thế việc quan sát bố cục và thử bàn phím trên màn hình.

Bộ test đối chiếu các giá trị gốc của `data/SieuThi.txt`. Nếu đã sửa dữ liệu này khi tập thao tác, khôi phục bản mẫu từ gói ZIP trước khi chạy test; nên tập trên một file có tên khác.

Linux/macOS với g++:

```sh
g++ -std=c++17 -O2 -Wall -Wextra -Wpedantic -IDungChung -ISanPham -IHoaDon -IThongKe -IChuongTrinh DungChung/TienIch.cpp SanPham/SanPham.cpp HoaDon/HoaDon.cpp ThongKe/ThongKe.cpp ChuongTrinh/LuuTru.cpp ChuongTrinh/Demo.cpp ChuongTrinh/main.cpp -o SieuThi
./SieuThi
```

Có thể dùng `cmake -S . -B build/cmake`, `cmake --build build/cmake --config Release`, rồi `ctest --test-dir build/cmake -C Release --output-on-failure`. Bản bàn giao đã kiểm tra bằng MSVC trên Windows; lệnh g++/CMake được cung cấp để tự biên dịch ở môi trường tương ứng.

## Dữ liệu và quy tắc

- `data/SieuThi.txt` là **một bản lưu chung** gồm sản phẩm, hóa đơn và chi tiết. Tồn kho trong file là số lượng **sau bán**; nạp file không trừ lại. Chọn gộp file thay cho gợi ý ba file trong kế hoạch để tránh lưu lệch kho và hóa đơn.
- Chọn menu 4 để lưu; menu 0 lưu rồi thoát. Đọc lại file cần nhập `DOC`, vì thao tác này bỏ thay đổi chưa lưu. File hỏng khi khởi động sẽ được báo lỗi và chương trình dừng.
- Với cửa sổ: bấm **Lưu dữ liệu** hoặc chọn lưu khi đóng. Dấu `*` trên tiêu đề nghĩa là chưa lưu. **Đọc lại file** hỏi xác nhận trước khi bỏ thay đổi và bản nháp. Nút lưu chỉ ghi các hóa đơn đã bấm **Thêm HD/Sửa HD**. Mỗi lần chỉ dùng một chương trình trên một file.
- Có thể chạy trên file riêng: `.\build\SieuThi.exe data\ThuNghiem.txt`. File chưa tồn tại bắt đầu rỗng. Menu 1 của mỗi nghiệp vụ **nhập thêm nhiều đối tượng**, không xóa danh sách cũ.
- Tiền dùng `long long`, đơn vị đồng; giá 1..1.000.000.000; tồn 0..1.000.000; số lượng bán 1..1.000.000; tối đa 1.000 sản phẩm, 1.000 hóa đơn, 1.000 dòng mỗi hóa đơn; tổng một hóa đơn tối đa 10^15 đồng. Nhờ đó tổng doanh thu tối đa 10^18, vẫn nằm trong `long long`.
- Mã gồm A-Z, 0-9, `_`, `-`, tối đa 20 ký tự. Tên tối đa 80 byte UTF-8, loại 40 byte, đơn vị 20 byte; các trường không được rỗng hoặc chứa ký tự điều khiển.
- Tìm tên không phân biệt hoa thường **ASCII**; dấu tiếng Việt phải gõ giống dữ liệu. Sắp tên theo chuỗi byte UTF-8 sau khi đổi chữ ASCII thường; chưa phải thứ tự từ điển tiếng Việt. Menu dùng tiếng Việt không dấu để dễ chạy trên máy phòng thi; dữ liệu có thể lưu UTF-8.
- Ngày đúng `dd/mm/yyyy`, năm 1900..9999. Khoảng giá và ngày lấy cả hai đầu; “dưới ngưỡng” và “lớn hơn ngưỡng” dùng so sánh nghiêm ngặt.
- Một sản phẩm xuất hiện một dòng trong một hóa đơn. Sửa hóa đơn là nhập lại toàn bộ nội dung; dòng còn tồn tại giữ tên và giá bán cũ, dòng mới dùng tên và giá hiện tại. Xóa hóa đơn nghĩa là hủy bán và hoàn kho. Nếu hoàn kho vượt giới hạn, thao tác bị từ chối toàn bộ.
- Không đổi mã hoặc xóa sản phẩm đang được hóa đơn tham chiếu. Sửa tên/giá sản phẩm không đổi lịch sử hóa đơn. Sửa tồn kho trực tiếp là điều chỉnh kiểm kê số lượng hiện có.
- Chương trình dành cho một người dùng, một tiến trình. Chưa có thuế, khuyến mãi, công nợ, nhập hàng riêng hoặc phân quyền.
