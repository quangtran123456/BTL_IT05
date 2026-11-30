"""Tao phu luc HTML ngoai tu ma nguon, khong chen chu thich dai vao code."""
from pathlib import Path
from html import escape
import re
import hashlib

ROOT = Path(__file__).resolve().parents[1]
FUNCTIONS = {
    'timSanPham': 'Tìm sản phẩm theo mã bằng cách duyệt các node; trả địa chỉ node hoặc nullptr.',
    'demSanPham': 'Đếm số node sản phẩm, tức số mã mặt hàng.',
    'sanPhamHopLe': 'Kiểm tra mã, tên, loại, đơn vị, giá và tồn của một sản phẩm.',
    'themSanPham': 'Kiểm tra rồi tạo node sản phẩm và nối vào cuối danh sách.',
    'suaSanPham': 'Tìm theo mã cũ, kiểm tra dữ liệu mới và liên kết hóa đơn rồi sửa sản phẩm.',
    'xoaSanPham': 'Chặn xóa sản phẩm đã bán; gỡ node hợp lệ khỏi danh sách rồi giải phóng.',
    'inSanPham': 'In thông tin một sản phẩm ra màn hình.',
    'inDanhSachSanPham': 'Duyệt và in từng sản phẩm; thông báo khi rỗng.',
    'timTheoTen': 'Tìm một phần tên sau khi đổi chữ ASCII về thường; in và đếm các kết quả.',
    'sapXepSanPham': 'Selection Sort theo mã, tên, giá hoặc tồn; đổi data giữa các node.',
    'giaiPhongSanPham': 'Xóa lần lượt các node sản phẩm để trả lại bộ nhớ.',
    'nhapSanPham': 'Nhập sáu trường thông tin của một sản phẩm, rồi trả bản ghi đó.',
    'menuSanPham': 'Lặp menu sản phẩm và gọi hàm theo lựa chọn người dùng.',
    'docSanPham': 'Đọc khối SANPHAM vào danh sách tạm; dùng lại kiểm tra sản phẩm và mã trùng.',
    'ghiSanPham': 'Ghi số sản phẩm và từng bản ghi ra luồng file do chương trình chính cung cấp.',
    'timHoaDon': 'Tìm node hóa đơn theo mã, không sửa danh sách.',
    'timChiTiet': 'Tìm một dòng sản phẩm trong danh sách chi tiết của một hóa đơn.',
    'demHoaDon': 'Đếm số node hóa đơn.',
    'daDuocBan': 'Kiểm tra có hóa đơn nào đang chứa mã sản phẩm cần xét hay không.',
    'themDong': 'Tạo dòng trong bản nháp, chụp tên/giá và cộng tiền; chưa trừ kho.',
    'hoaDonHopLe': 'Kiểm tra hóa đơn, từng chi tiết và tổng tiền trước khi chấp nhận.',
    'kiemTraKho': 'Tính thử tồn mới cho mọi sản phẩm; từ chối nếu âm hoặc vượt giới hạn.',
    'soLuongTrongHoaDon': 'Lấy lượng của một sản phẩm trong hóa đơn; không có hóa đơn hoặc không có dòng thì trả 0.',
    'capNhatKho': 'Áp dụng tồn hiện tại cộng lượng cũ trừ lượng mới sau bước kiểm tra.',
    'themHoaDon': 'Kiểm tra, trừ kho, nối node hóa đơn và chuyển chi tiết từ bản nháp.',
    'suaHoaDon': 'Kiểm tra toàn bộ bản thay thế, cập nhật chênh lệch kho và thay chi tiết.',
    'xoaHoaDon': 'Hoàn kho, gỡ hóa đơn và xóa danh sách chi tiết của nó.',
    'inHoaDon': 'In mã, ngày, các dòng số lượng nhân đơn giá và tổng tiền hóa đơn.',
    'inDanhSachHoaDon': 'Duyệt danh sách để in từng hóa đơn.',
    'timTheoNgay': 'In tất cả hóa đơn có ngày bán đúng ngày tìm và trả số kết quả.',
    'giaiPhongChiTiet': 'Xóa các node chi tiết của một hóa đơn; đặt tổng tiền về 0.',
    'giaiPhongHoaDon': 'Dọn bộ nhớ hóa đơn và chi tiết; không thực hiện nghiệp vụ hoàn kho.',
    'nhapHoaDon': 'Nhập bản nháp nhiều dòng, cho phép hủy bằng mã sản phẩm 0.',
    'menuHoaDon': 'Lặp menu hóa đơn; tạo bản nháp độc lập khi thêm hoặc sửa.',
    'docHoaDon': 'Đọc hóa đơn và các chi tiết vào danh sách tạm; không bán hàng hay trừ kho.',
    'ghiHoaDon': 'Ghi số hóa đơn, mỗi hóa đơn và các dòng chi tiết ra luồng file.',
    'tongDoanhThu': 'Cộng tổng tiền của tất cả hóa đơn đang được quản lý.',
    'tongTonKho': 'Cộng số lượng tồn hiện tại của tất cả sản phẩm.',
    'trungBinhHoaDon': 'Lấy tổng tiền chia số hóa đơn; trả 0 nếu danh sách rỗng.',
    'sanPhamGiaCucTri': 'Tìm giá cực trị, rồi in mọi sản phẩm có cùng giá đó.',
    'hoaDonCucTri': 'Tìm tổng tiền cực trị, rồi in mọi hóa đơn cùng giá trị đó.',
    'tonDuoiNguong': 'In và đếm sản phẩm có tồn nhỏ hơn ngưỡng.',
    'hetHang': 'Dùng hàm lọc tồn nhỏ hơn 1 để tìm tồn bằng 0.',
    'giaTrongKhoang': 'In và đếm sản phẩm có giá trong khoảng, lấy cả hai đầu.',
    'hoaDonTrenNguong': 'In và đếm hóa đơn có tổng tiền lớn hơn ngưỡng, không lấy bằng.',
    'doanhThuTheoNgay': 'Kiểm tra khoảng ngày rồi cộng tiền các hóa đơn nằm trong khoảng.',
    'inThongKeTongHop': 'In năm kết quả tổng doanh thu, tồn, trung bình và hai số đếm.',
    'menuThongKe': 'Lặp menu thống kê và hỏi tham số cho các phép lọc.',
    'docNoiDung': 'Phân tích từng khối của file và dựng danh sách tạm, không trừ lại kho.',
    'docDuLieu': 'Đọc vào danh sách tạm; chỉ thay dữ liệu hiện tại khi toàn file đúng.',
    'luuDuLieu': 'Kiểm tra dữ liệu, ghi file tạm, rồi thay một file chính chứa toàn bộ dữ liệu.',
    'chayDemo': 'Tạo dữ liệu riêng và gọi lần lượt các nhóm chức năng theo thang điểm.',
    'main': 'Điểm bắt đầu chương trình: khởi động, điều phối và dọn bộ nhớ.',
    'maHopLe': 'Kiểm tra mã có đúng độ dài và các ký tự cho phép.',
    'chuoiHopLe': 'Kiểm tra chuỗi không rỗng, không quá dài và không có ký tự điều khiển.',
    'ngayHopLe': 'Kiểm tra định dạng ngày và số ngày thực tế, có xét năm nhuận.',
    'khoaNgay': 'Đổi ngày đã hợp lệ từ dd/mm/yyyy sang số yyyymmdd.',
    'chuThuong': 'Đổi A đến Z sang a đến z; giữ các byte UTF-8 khác.',
    'nhapChuoi': 'Đọc cả dòng, bỏ khoảng trắng hai đầu và phát hiện kết thúc đầu vào.',
    'nhapSo': 'Lặp nhập cho đến khi có đúng một số nguyên nằm trong giới hạn.',
    'kiemTra': 'Ghi PASS/FAIL cho một khẳng định kiểm thử và tăng bộ đếm tương ứng.',
    'taoMau': 'Nạp dữ liệu mẫu cho một nhóm kiểm thử.',
    'chupDuLieu': 'Chuyển toàn bộ dữ liệu thành chuỗi để kiểm tra trước/sau có giống nhau.',
    'testSanPham': 'Chạy nhóm test sản phẩm, sắp xếp, ngày và giới hạn.',
    'testHoaDon': 'Chạy nhóm test hóa đơn, giá lịch sử và kho.',
    'testThongKe': 'Chạy nhóm test tổng, cực trị, đếm và các điều kiện.',
    'testLuuTru': 'Chạy nhóm test đọc/ghi, file lỗi và bảo toàn dữ liệu cũ.',
}
FUNCTIONS.update({
    'sangRong':'Đổi chuỗi UTF-8 trong dữ liệu thành chuỗi wchar_t để Windows hiển thị đúng dấu.',
    'sangUTF8':'Đổi chữ lấy từ control Windows về UTF-8 để lưu trong bản ghi C++.',
    'taoDieuKhien':'Tạo một control con, đặt mã nhận diện, vị trí và font chữ.',
    'taoNhan':'Tạo dòng nhãn chỉ để đọc trên cửa sổ.',
    'taoO':'Tạo ô nhập một dòng và giới hạn độ dài được nhập.',
    'taoNut':'Tạo nút bấm; mã id cho biết phải gọi chức năng nào.',
    'taoBang':'Tạo bảng có cột, chọn cả dòng và có đường kẻ.',
    'themCot':'Thêm tiêu đề và độ rộng cho một cột của bảng.',
    'datO':'Ghi chuỗi vào một ô của bảng; cột 0 tạo dòng mới.',
    'docO':'Đọc hết chữ trong một control và chuyển về UTF-8.',
    'dienO':'Đặt nội dung hiển thị của ô hoặc nhãn từ chuỗi UTF-8.',
    'docSo':'Phân tích toàn bộ ô nhập, từ chối ký tự thừa và số ngoài giới hạn.',
    'luaChon':'Lấy chỉ số đang chọn trong hộp danh sách, bắt đầu từ 0.',
    'themLuaChon':'Thêm một mục vào hộp chọn và chọn mục đầu nếu chưa có lựa chọn.',
    'maDongChon':'Lấy mã ở cột đầu của dòng bảng đang chọn, không có thì trả chuỗi rỗng.',
    'baoLoi':'Hiện hộp lỗi; riêng bản test lưu lỗi vào chuỗi để kiểm tra tự động.',
    'hoi':'Hỏi Có hoặc Không trước thao tác; bản test tự trả Có trên dữ liệu thử.',
    'baoDaSua':'Đánh dấu dữ liệu chưa lưu, thêm dấu sao ở tiêu đề và báo trạng thái.',
    'luuFile':'Gọi hàm lưu chung; thành công mới bỏ dấu chưa lưu.',
    'xuLyTrang':'Chuyển sự kiện từ trang con về cửa sổ chính để điều phối.',
    'xuLyCuaSo':'Nhận sự kiện bấm nút, chọn dòng, đóng cửa sổ và gọi hàm phù hợp.',
    'WinMain':'Điểm bắt đầu bản cửa sổ: nạp file, tạo control, xử lý sự kiện và dọn bộ nhớ.',
    'taoTrangSanPham':'Tạo bảng, ô nhập và các nút của trang Sản phẩm.',
    'napBangSanPham':'Duyệt danh sách sản phẩm và ghi các dòng thỏa bộ lọc lên bảng.',
    'xoaOSanPham':'Làm trống ô sản phẩm để nhập mã mới, bỏ mã cũ đang sửa.',
    'chonSanPham':'Tìm node theo mã của dòng đã chọn rồi điền các ô bên phải.',
    'xuLySanPham':'Đọc ô nhập và gọi tìm, sắp xếp, thêm, sửa hoặc xóa sản phẩm theo mã nút.',
    'taoTrangHoaDon':'Tạo bảng hóa đơn, các ô và bảng chi tiết bản nháp.',
    'napChiTiet':'Hiện các node chi tiết trong bản nháp và tổng tiền hiện có.',
    'coNhapHoaDon':'Kiểm tra có nội dung nháp chưa ghi hoặc ô hóa đơn đã đổi hay không.',
    'boNhapHoaDon':'Giải phóng chi tiết nháp, làm trống mã và lấy ngày hiện tại.',
    'napChonSanPham':'Nạp hộp chọn sản phẩm theo danh sách hiện tại kèm số tồn.',
    'napBangHoaDon':'Duyệt hóa đơn và hiện những dòng thỏa mã hoặc ngày đang tìm.',
    'chonHoaDon':'Chép từng dòng của hóa đơn đã chọn sang nháp độc lập, giữ tên và giá cũ.',
    'chonDongHoaDon':'Đưa mã hàng và lượng của dòng chi tiết đã chọn vào các ô để dễ sửa.',
    'xuLyHoaDon':'Điều khiển tìm, sửa bản nháp, ghi hóa đơn hoặc hủy và hoàn kho.',
    'taoTrangThongKe':'Tạo hộp chọn nội dung, hai tham số và ô kết quả thống kê.',
    'xuLyThongKe':'Kiểm tra tham số, gọi hàm thống kê có sẵn rồi hiện chuỗi kết quả.',
    'kiemThuCuaSo':'Kiểm tra các sự kiện trên control thật bằng bản sao dữ liệu, ghi bảng PASS/FAIL.',
    'bam':'Trong bộ test: gửi đúng sự kiện bấm nút đến cửa sổ chính.',
    'dien':'Trong bộ test: tìm ô theo mã rồi đặt dữ liệu đầu vào.',
    'chonMa':'Trong bộ test: tìm dòng bảng theo mã rồi chọn dòng đó.',
    'kiem':'Ghi một kiểm tra sự kiện cửa sổ vào file kết quả và đếm lỗi.'
})
MEANINGS = {
    'head': 'địa chỉ node đầu', 'next': 'địa chỉ node tiếp theo', 'data': 'bản ghi trong node',
    'sp': 'danh sách hoặc bản ghi sản phẩm', 'hd': 'danh sách hoặc bản ghi hóa đơn',
    'ds': 'danh sách đang xử lý', 'p': 'node đang xét', 'q': 'node được duyệt thêm',
    'truoc': 'node ngay trước node cần xóa', 'chon': 'node tốt nhất tìm được trong lượt sắp xếp',
    'node': 'node mới tạo', 'n': 'số lượng hoặc bộ đếm', 'i': 'chỉ số vòng lặp',
    'j': 'chỉ số vòng lặp bên trong', 'k': 'tiêu chí hoặc lượt đang xét',
    'loi': 'thông báo lý do thất bại', 'tong': 'biến cộng dồn', 'tongTien': 'tổng tiền hóa đơn',
    'tonKho': 'số lượng còn trong kho', 'donGia': 'giá của một đơn vị', 'soLuong': 'lượng bán',
    'ma': 'mã định danh', 'maSP': 'mã sản phẩm', 'maCu': 'mã trước khi sửa',
    'ten': 'tên sản phẩm', 'tenSP': 'tên lưu tại thời điểm bán', 'loai': 'nhóm sản phẩm',
    'donVi': 'đơn vị tính', 'ngay': 'ngày bán', 'chiTiet': 'đầu danh sách chi tiết',
    'nhap': 'hóa đơn nháp chưa ghi nhận', 'cu': 'dữ liệu cũ trước thao tác',
    'moi': 'dữ liệu mới dự kiến', 'x': 'bản ghi tạm', 'ct': 'một chi tiết hóa đơn',
    'tien': 'số tiền của một dòng hoặc giá trị đang xét', 'tonMoi': 'tồn sau khi cộng cũ trừ mới',
    'a': 'dòng chi tiết cũ', 'b': 'dòng chi tiết mới', 'soDong': 'số dòng chi tiết',
    'cuoi': 'node chi tiết cuối cùng', 'spTam': 'danh sách sản phẩm tạm khi đọc',
    'hdTam': 'danh sách hóa đơn tạm khi đọc', 'file': 'đường dẫn file chính',
    'tam': 'đường dẫn file tạm', 'in': 'luồng đọc dữ liệu', 'out': 'luồng ghi dữ liệu',
    'ec': 'mã lỗi thao tác file', 'ok': 'cờ cho biết thao tác thành công',
    'c': 'lựa chọn menu hoặc ký tự đang xét tùy hàm', 'tu': 'đầu khoảng', 'den': 'cuối khoảng',
    'nguong': 'giá trị ranh giới lọc', 'lonNhat': 'chọn lớn nhất hay nhỏ nhất',
    'tang': 'chọn thứ tự tăng hay giảm', 'soSanh': 'kết quả so sánh hai sản phẩm',
    'soLuongCu': 'lượng đã bán trong hóa đơn cũ', 'soLuongMoi': 'lượng dự kiến bán trong hóa đơn mới',
    'dong': 'dòng sản phẩm vừa tìm được trong hóa đơn', 'dongCu': 'dòng của hóa đơn cũ dùng để giữ tên và giá',
    'luaChon': 'số mục vừa chọn trong menu', 'soKetQua': 'số bản ghi thỏa điều kiện',
    'ngayTu': 'ngày đầu khoảng đã đổi sang số yyyymmdd', 'ngayDen': 'ngày cuối khoảng đã đổi sang số yyyymmdd',
    'tenCanTim': 'từ khóa tên đã đổi chữ ASCII về thường một lần',
    'phienBan': 'phiên bản định dạng file', 'nhan': 'tên khối dữ liệu',
    'argc': 'số tham số dòng lệnh kể cả tên chương trình', 'argv': 'các tham số dòng lệnh',
    'truot': 'số khẳng định không đạt', 'dat': 'số khẳng định đạt', 'bang': 'file kết quả test',
    'truocDuLieu': 'bản lưu trước thao tác', 'truoc': 'node trước hoặc ảnh dữ liệu trước trong bộ test',
    'module': 'nhóm kiểm thử cần chạy', 'ketQua': 'mã kết thúc trả cho hệ điều hành',
}
LIBS = {'iostream':'nhập và xuất ra màn hình', 'string':'lưu và xử lý chuỗi',
        'iosfwd':'khai báo tên các kiểu luồng istream và ostream dùng trong giao diện đọc ghi',
        'sstream':'đọc hoặc ghép dữ liệu qua chuỗi', 'fstream':'đọc và ghi file',
        'iomanip':'quoted, độ chính xác và cách in số', 'filesystem':'đường dẫn và thao tác file/thư mục',
        'utility':'swap để đổi hai bản ghi', 'stdexcept':'báo lỗi khi hết đầu vào',
        'system_error':'lưu mã lỗi file', 'windows.h':'cửa sổ, control và các hàm hệ điều hành Windows',
        'commctrl.h':'bảng ListView và các sự kiện chọn dòng', 'shellapi.h':'tách tham số dòng lệnh Windows có dấu cách',
        'cstdio':'định dạng ngày bằng snprintf'}

WINDOWS_API = {
    'CreateWindowExW':'Tạo cửa sổ hoặc control Windows; các số sau là vị trí và kích thước.',
    'SendMessageW':'Gửi yêu cầu tới control hoặc cửa sổ; mã thông điệp quyết định thao tác.',
    'ShowWindow':'Hiện hoặc ẩn cửa sổ/trang đã tạo.',
    'SetWindowTextW':'Thay chữ hiển thị của ô, nhãn hoặc tiêu đề cửa sổ.',
    'GetWindowTextLengthW':'Lấy độ dài chữ để cấp đủ chỗ chứa.',
    'GetWindowTextW':'Đọc nội dung Unicode đang hiển thị vào bộ đệm.',
    'MessageBoxW':'Hiện hộp thông báo hoặc xác nhận và lấy nút người dùng chọn.',
    'GetDlgItem':'Tìm control con theo mã id trong trang.',
    'SetFocus':'Chuyển con trỏ nhập bàn phím đến ô cần sửa.',
    'ListView_':'Thao tác bảng ListView; dữ liệu chính vẫn ở danh sách liên kết.',
    'MultiByteToWideChar':'Đổi chuỗi UTF-8 thành wchar_t cho Windows.',
    'WideCharToMultiByte':'Đổi chuỗi wchar_t thành UTF-8 để đưa về dữ liệu C++.',
    'reinterpret_cast':'Chuyển kiểu mã nhận diện/con trỏ theo chữ ký hàm Windows.',
    'GetMessageW':'Đợi thông điệp tiếp theo; kết quả 0 nghĩa là nhận lệnh kết thúc.',
    'IsDialogMessageW':'Xử lý chuyển ô bằng Tab và phím điều hướng trong các control.',
    'TranslateMessage':'Chuyển sự kiện phím thành ký tự để nhập vào ô.',
    'DispatchMessageW':'Chuyển thông điệp đến hàm xử lý của cửa sổ tương ứng.',
    'DefWindowProcW':'Nhờ Windows xử lý sự kiện mà chương trình không xử lý riêng.',
    'DestroyWindow':'Hủy cửa sổ cùng các control con đã tạo.',
    'PostQuitMessage':'Gửi lệnh kết thúc vòng lặp thông điệp.',
    'RegisterClassW':'Đăng ký tên lớp cửa sổ và hàm nhận sự kiện của lớp đó.',
    'CreateFontW':'Tạo font chữ dùng chung cho các nhãn và ô.',
    'DeleteObject':'Giải phóng tài nguyên Windows đã tạo, ở đây là font chữ.',
    'GetLocalTime':'Lấy ngày giờ hiện tại từ máy để điền ngày hóa đơn ban đầu.',
    'std::snprintf':'Ghép ngày tháng thành chuỗi có đủ hai chữ số ngày và tháng.'
}


def words(line):
    used = []
    for key in re.findall(r'\b[A-Za-z_][A-Za-z_0-9]*\b', line):
        if key in MEANINGS and key not in used:
            used.append(key)
    return '; '.join(f'{k}: {MEANINGS[k]}' for k in used[:4])


def explain(line, current):
    s = line.strip()
    if not s: return 'Dòng trống để tách các phần cho dễ đọc; không thực thi.'
    if s.startswith('//'): return 'Chú thích của tác giả; giúp hiểu ý định, không được máy thực thi.'
    if s.startswith('#pragma once'): return 'Chỉ nạp nội dung file .h này một lần trong mỗi đơn vị biên dịch.'
    if s.startswith('#pragma'): return 'Thiết lập liên kết hoặc manifest Windows theo chỉ dẫn của bộ biên dịch.'
    if s.startswith('#include'):
        name = re.search(r'[<"]([^>"]+)',s).group(1)
        return 'Nạp khai báo ' + (LIBS.get(name) or ('các hàm và kiểu dữ liệu trong ' + name)) + '.'
    if s.startswith('#ifdef'): return 'Chỉ biên dịch khối kế tiếp khi macro ' + s.split()[-1] + ' đã được bật.'
    if s.startswith('#ifndef'): return 'Chỉ biên dịch khối kế tiếp khi macro ' + s.split()[-1] + ' chưa được định nghĩa.'
    if s.startswith('#else'): return 'Nhánh biên dịch khi điều kiện macro trước đó không đúng.'
    if s.startswith('#endif'): return 'Kết thúc khối điều kiện biên dịch.'
    if s.startswith('#define'):
        return 'Đặt macro ' + s.split()[-1] + '; NOMINMAX tránh trùng min/max, UNICODE chọn hàm Windows dùng wchar_t.'
    if s.startswith('struct '):
        name = s.split()[1].strip('{;')
        if s.endswith(';') and '{' not in s: return 'Khai báo trước tên kiểu ' + name + ' để các hàm có thể nhận tham số kiểu này.'
        if name.startswith('Node'): return 'Định nghĩa một node: gồm dữ liệu và địa chỉ next để nối các node.'
        if name.startswith('DanhSach'): return 'Định nghĩa danh sách; chỉ cần head để nhớ node đầu. head rỗng nghĩa là danh sách rỗng.'
        return 'Định nghĩa kiểu bản ghi ' + name + '; các dòng sau là các thông tin cần lưu.'
    declaration = re.match(r'(?:static\s+)?(?:void|bool|int|double|HWND|LRESULT|long long|std::wstring|std::string|Node\w+\*|SanPham)\s+(?:(?:CALLBACK|WINAPI)\s+)?(\w+)\(',s)
    if declaration and declaration.group(1) in FUNCTIONS:
        name = declaration.group(1)
        return ('Khai báo giao diện hàm. ' if s.endswith(';') else 'Bắt đầu định nghĩa hàm. ') + FUNCTIONS[name]
    for api, note in WINDOWS_API.items():
        if api in s: return note
    if s in ('{','};','}'):
        return {'{':'Mở một khối lệnh; các biến tạo trong khối có phạm vi dùng ở đây.',
                '}':'Đóng khối lệnh đang xét; tiếp tục ở lệnh sau khối.',
                '};':'Kết thúc định nghĩa cấu trúc dữ liệu.'}[s]
    if s.startswith('switch'):
        return 'Chọn một nhánh case theo số mục người dùng vừa nhập trong menu.'
    if s.startswith('case '):
        return 'Thực hiện nhóm lệnh khi lựa chọn trùng số đứng sau case; break kết thúc nhánh.'
    if s == 'break;': return 'Kết thúc nhánh switch hiện tại; tiếp tục vòng lặp menu.'
    if s.startswith('} catch') or s.startswith('catch'):
        return 'Bắt lỗi để dọn dữ liệu và báo kết quả; throw bên trong sẽ chuyển lỗi lên hàm gọi.'
    if s.startswith('} else') or s.startswith('else'):
        return 'Thực hiện nhánh này khi điều kiện if tương ứng không đúng. ' + actions(s)
    if s.startswith('for ') or s.startswith('for('):
        if '->next' in s:
            detail = 'Duyệt danh sách bằng con trỏ: bắt đầu ở node đầu, còn node thì xử lý, rồi bước qua next.'
            if 'p->next' in s and 'q =' in s: detail = 'Duyệt phần danh sách sau p bằng q để so sánh hoặc tìm mã trùng.'
            return detail + ' ' + actions(s)
        if 'const SanPham&' in s: return 'Lấy lần lượt từng sản phẩm mẫu bằng tham chiếu chỉ đọc rồi thêm vào danh sách.'
        return 'Lặp theo bộ đếm; kiểm tra điều kiện trước mỗi lượt và tăng bộ đếm sau mỗi lượt. ' + actions(s)
    if s.startswith('while'):
        if 'p->next' in s or 'q->next' in s: return 'Đi qua các node cho đến khi gặp node cuối, tức next bằng nullptr.'
        if 'ds.head' in s or 'hd.chiTiet' in s: return 'Lặp khi danh sách còn node; mỗi lượt lấy ra một node để giải phóng.'
        if 'true' in s: return 'Lặp menu hoặc nhập lại cho đến khi return, break hoặc lỗi EOF kết thúc vòng lặp.'
        return 'Lặp khi còn node và chưa gặp mã cần tìm; đồng thời nhớ node đứng trước.'
    if s.startswith('if ') or s.startswith('if('):
        if '!p)' in s: start = 'Nếu chưa tìm thấy node cần xử lý, '
        elif '!ds.head' in s or '!sp.head' in s or '!hd.head' in s: start = 'Nếu danh sách đang rỗng, '
        elif 'truoc)' in s: start = 'Nếu có node đứng trước, '
        elif '!c)' in s: start = 'Nếu lựa chọn bằng 0, '
        elif 'soSanh == 0' in s: start = 'Nếu hai giá trị chính bằng nhau, so sánh mã làm tiêu chí phụ; '
        elif 'in >>' in s: start = 'Kiểm tra các giá trị vừa đọc và điều kiện của khối file; '
        elif 'tonMoi < 0' in s: start = 'Nếu tồn tính thử âm hoặc vượt giới hạn, '
        elif 'tien > MAX_TONG_HD' in s: start = 'Nếu cộng thêm dòng này sẽ vượt tổng tiền cho phép, '
        elif 'std::getline' in s: start = 'Nếu không đọc được dòng vì hết đầu vào, '
        else: start = 'Kiểm tra điều kiện trong ngoặc; khi đúng thì '
        return start + actions(s)
    if 'std::cout' in s or 'std::cerr' in s:
        return 'In thông báo hoặc kết quả ra màn hình. << nối từng phần cần in; \\n là xuống dòng.'
    if 'kiemTra(' in s: return 'So sánh điều kiện thực tế với điều mong đợi; ghi mã ca và PASS/FAIL vào bảng kết quả.'
    if s.startswith('return'):
        if 'nullptr' in s: return 'Trả địa chỉ rỗng: đã duyệt hết nhưng không tìm thấy node phù hợp.'
        if 'false' in s: return 'Kết thúc hàm với kết quả sai/thất bại để người gọi không ghi nhận thao tác.'
        if 'true' in s: return 'Kết thúc hàm với kết quả đúng/thành công.'
        if s == 'return;': return 'Rời hàm hiện tại và quay về nơi gọi; thường là quay lại menu trước.'
        if s == 'return 0;': return 'Trả số 0: không có kết quả, tổng rỗng hoặc chương trình kết thúc thành công tùy hàm.'
        return 'Trả giá trị tính được cho nơi gọi hàm. ' + words(s)
    if 'new Node' in s: return 'Xin bộ nhớ cho một node mới, chép bản ghi vào data và đặt next rỗng để chưa nối tiếp node khác.'
    if 'delete ' in s: return 'Trả bộ nhớ node đã gỡ khỏi danh sách; không dùng lại con trỏ đó sau delete.'
    if 'std::swap' in s: return 'Đổi toàn bộ bản ghi data giữa hai node; liên kết next không thay đổi.'
    if re.search(r'\b(?:giaiPhong|them|sua|xoa|in|sapXep|tim|doc|luu|menu|test)\w*\(',s):
        calls = [name for name in FUNCTIONS if re.search(r'\b'+name+r'\(',s)]
        if calls: return 'Gọi hàm: ' + ' '.join(FUNCTIONS[name] for name in calls[:2])
    if 'nhap.chiTiet = nullptr' in s: return 'Bỏ con trỏ khỏi bản nháp vì danh sách hóa đơn đã nhận quyền sở hữu các node; tránh xóa hai lần.'
    if '->next =' in s or '.head =' in s:
        if '->next' in s and '.head' in s: return 'Đổi head sang node tiếp theo trước khi xóa node đầu cũ.'
        return 'Nối lại danh sách bằng cách cập nhật địa chỉ node tiếp theo hoặc địa chỉ head. ' + words(s)
    if 'p = p->next' in s or 'q = q->next' in s: return 'Chuyển con trỏ sang node tiếp theo; không tạo bản sao dữ liệu.'
    if '+=' in s or '++' in s:
        if 'tonKho' in s: return 'Cập nhật tồn kho theo lượng cũ cộng lại và lượng mới trừ đi.'
        return 'Tăng bộ đếm hoặc cộng dồn giá trị mới vào biến đang có. ' + words(s)
    if '-=' in s: return 'Trừ phần cần điều chỉnh khỏi biến hiện tại. ' + words(s)
    if 'loi.clear()' in s: return 'Xóa thông báo lỗi cũ trước khi thực hiện yêu cầu mới.'
    if '.close()' in s: return 'Đóng file để hoàn tất việc ghi trước khi kiểm tra lỗi hoặc đọc lại.'
    if 'std::quoted' in s: return 'Ghi/đọc chuỗi có dấu cách trong cặp nháy; dấu nháy bên trong và gạch chéo được escape.'
    if 'MoveFileExW' in s: return 'Nhờ Windows thay file chính bằng file tạm đã ghi xong; không thực hiện nghiệp vụ kho ở đây.'
    if 'SetConsole' in s: return 'Chọn UTF-8 cho đầu vào hoặc đầu ra console Windows.'
    if 'filesystem::' in s:
        if 'rename' in s: return 'Đổi tên file tạm thành file chính; nhận lỗi qua ec nếu thất bại.'
        if 'remove' in s: return 'Dọn file tạm sau khi lưu thất bại; không xóa file chính.'
        if 'create_directories' in s: return 'Tạo thư mục chứa dữ liệu hoặc kết quả nếu chưa có.'
        return 'Tạo hoặc dùng đường dẫn file bằng thư viện filesystem. ' + words(s)
    if s.startswith('throw'): return 'Phát sinh hoặc chuyển tiếp lỗi để nơi gọi xử lý, tránh tiếp tục với đầu vào thiếu.'
    if s.startswith('std::ifstream'): return 'Mở file làm nguồn đọc; cần kiểm tra trạng thái trước khi dùng.'
    if s.startswith('std::ofstream'): return 'Mở file làm nơi ghi; không phải là dữ liệu danh sách trong bộ nhớ.'
    if s.startswith('const '): return 'Khai báo giá trị hoặc tham chiếu chỉ đọc tại đây. ' + words(s)
    if '=' in s:
        if 'static_cast<double>' in s: return 'Chuyển tổng sang số thực trước khi chia để không mất phần thập phân.'
        if 'static_cast' in s: return 'Đổi kiểu số tường minh rồi gán; số đã được kiểm tra giới hạn trước khi chuyển.'
        if 'loi =' in s: return 'Ghi lý do cụ thể vào chuỗi loi để nơi gọi có thể in thông báo.'
        return 'Khởi tạo hoặc gán giá trị cho biến/trường dữ liệu. ' + words(s)
    if s.endswith(';') and '(' not in s:
        return 'Khai báo biến hoặc trường để lưu dữ liệu cần dùng. ' + words(s)
    if s.startswith('>>') or s.startswith('<<') or s.startswith('out <<'):
        return 'Tiếp tục đọc/ghi các trường theo đúng thứ tự định dạng hoặc ghép nội dung cần in.'
    if s.startswith('&&') or s.startswith('||'):
        return 'Nối điều kiện với dòng trước: && cần cả hai đúng; || chỉ cần một vế đúng.'
    return 'Tiếp tục câu lệnh hoặc danh sách tham số ở dòng trước. ' + words(s)


def actions(s):
    result = []
    if 'loi =' in s: result.append('ghi thông báo giải thích nguyên nhân')
    if 'return false' in s: result.append('trả thất bại và dừng hàm')
    elif 'return true' in s: result.append('trả thành công')
    elif 'return nullptr' in s: result.append('trả địa chỉ rỗng')
    elif 'return;' in s: result.append('quay về menu/hàm gọi trước đó')
    elif 'return p' in s: result.append('trả địa chỉ node đã tìm được')
    if 'continue;' in s: result.append('bỏ lượt này và quay lại đầu vòng lặp')
    if 'break;' in s: result.append('thoát vòng lặp')
    if 'std::cout' in s: result.append('in thông báo hoặc bản ghi')
    if 'throw' in s: result.append('báo lỗi để nơi gọi xử lý')
    if '++n' in s: result.append('tăng số kết quả thêm một')
    if 'chon = q' in s: result.append('chọn q làm node tốt hơn trong lượt sắp xếp')
    if not result: result.append('thực hiện khối lệnh hoặc câu lệnh đi kèm điều kiện')
    return ', '.join(result) + '.'


def main():
    files = sorted(p for folder in ['DungChung','SanPham','HoaDon','ThongKe','ChuongTrinh','GiaoDien','tests']
                   for p in (ROOT/folder).iterdir() if p.suffix in ('.h','.cpp'))
    sections = []
    hashes = []
    for path in files:
        relative = path.relative_to(ROOT).as_posix()
        anchor = re.sub(r'[^A-Za-z0-9]','_',relative)
        lines = path.read_text(encoding='utf-8').splitlines()
        rows = []
        current = ''
        for number, line in enumerate(lines,1):
            match = re.match(r'(?:static\s+)?(?:void|bool|int|double|HWND|LRESULT|long long|std::wstring|std::string|Node\w+\*|SanPham)\s+(?:(?:CALLBACK|WINAPI)\s+)?(\w+)\(',line.strip())
            if match and match.group(1) in FUNCTIONS: current = match.group(1)
            note = explain(line,current)
            rows.append(f'<tr id="{anchor}-L{number}"><td class="num"><a href="#{anchor}-L{number}">{number}</a></td><td class="code"><code>{escape(line) or " "}</code></td><td>{escape(note)}</td></tr>')
        digest = hashlib.sha256(path.read_bytes()).hexdigest()
        hashes.append(f'{relative}  {digest}')
        sections.append(f'<section data-module="{path.parent.name}"><h2 id="{anchor}">{escape(relative)}</h2><p>{len(lines)} dòng. Đối chiếu số ở cột trái với trình soạn thảo. Mã SHA256: <small>{digest}</small></p><table><thead><tr><th>Dòng</th><th>Mã C++</th><th>Giải thích ngắn</th></tr></thead><tbody>{"".join(rows)}</tbody></table></section>')
    dictionary = ''.join(f'<tr><td><code>{k}</code></td><td>{v}</td></tr>' for k,v in {
        'struct':'Một mẫu phiếu gồm nhiều thông tin; ví dụ phiếu sản phẩm.',
        'Node* p':'p giữ địa chỉ một node; không phải toàn bộ node.',
        'p->data':'Đi theo địa chỉ p rồi lấy bản ghi data trong node đó.',
        'nullptr':'Không trỏ tới node nào; dùng cho danh sách rỗng và cuối danh sách.',
        '&':'Trong khai báo tham số: tham chiếu đến biến gốc; sửa biến đó sẽ ảnh hưởng bên gọi.',
        'const':'Không gán lại giá trị qua tên/tham chiếu này. Cần giữ quy ước chỉ đọc với các con trỏ bên trong.',
        'new và delete':'Xin bộ nhớ cho node và trả lại khi node không còn dùng.',
        'bool và !':'bool chỉ có true/false; dấu ! đảo đúng thành sai và ngược lại.',
        '== và =':'== so sánh bằng; = gán giá trị. Không dùng nhầm hai dấu này.',
        '&& và ||':'Và: cả hai đúng; hoặc: ít nhất một đúng. C++ có thể bỏ qua vế phải khi đã biết kết quả.',
        '? :':'Cách viết ngắn của chọn một trong hai giá trị theo điều kiện.',
        'long long':'Số nguyên lớn để lưu tiền đồng mà không có sai số số thực.',
        'static ở đầu hàm':'Hàm chỉ dùng bên trong file .cpp này, giúp giấu các bước nội bộ.',
        '.h và .cpp':'.h công bố kiểu/hàm để file khác gọi; .cpp chứa các bước thực hiện.',
        'O(n) và O(n²)':'Số bước tăng gần theo n hoặc n nhân n khi số phần tử tăng.',
    }.items())
    options = ''.join(f'<option>{x}</option>' for x in ['DungChung','SanPham','HoaDon','ThongKe','ChuongTrinh','GiaoDien','tests'])
    nav = ''.join(f'<li><a href="#{re.sub(r"[^A-Za-z0-9]","_",p.relative_to(ROOT).as_posix())}">{p.relative_to(ROOT).as_posix()}</a></li>' for p in files)
    html = '''<!doctype html><html lang="vi"><meta charset="utf-8"><meta name="viewport" content="width=device-width,initial-scale=1"><title>Giải thích từng dòng mã C++ đề 02</title>
<style>body{font:16px/1.55 'Segoe UI',Arial,sans-serif;color:#17212b;margin:0 auto;max-width:1600px;padding:28px}h1,h2{color:#152c42}h2{scroll-margin-top:95px}p{max-width:1100px}.bar{position:sticky;top:0;background:#eef3f7;padding:12px;z-index:2;display:flex;gap:14px;flex-wrap:wrap;border-bottom:1px solid #bbc8d2}select,input{font:inherit;padding:7px}input{width:350px}table{border-collapse:collapse;width:100%;margin:15px 0 45px;table-layout:fixed}td,th{padding:9px 12px;border:1px solid #d3dce4;vertical-align:top;overflow-wrap:anywhere}th{background:#e8eef4;text-align:left}th:first-child{width:48px}th:nth-child(2){width:49%}td.num{color:#64758a;font-size:13px}td.code{white-space:pre-wrap;background:#fafbfc}code{font:13px/1.6 Consolas,monospace}tr:target td{background:#fff1bb}li{display:inline-block;margin:4px 16px 4px 0}small{font-size:11px}a{color:#175989}@media(max-width:800px){body{padding:14px}table{table-layout:auto}th:nth-child(2){width:40%}code{font-size:11px}td{padding:6px}}@media print{.bar,nav{display:none}body{padding:0}table{font-size:10pt}code{font-size:8pt}h2{break-before:page}tr{break-inside:avoid}}</style>
<h1>Giải thích từng dòng mã C++ đề 02</h1><p>Đọc theo thứ tự: từ vựng cơ bản → file .h của phần mình → file .cpp → Test của phần mình. Mỗi hàng ứng với đúng một dòng mã, kể cả dòng trống. Tài liệu tách khỏi code để mã nguồn gọn khi học và bảo vệ. Bộ test là mã kiểm tra, không phải nghiệp vụ bổ sung.</p><div class="bar"><label>Nghiệp vụ <select id="module"><option>Tất cả</option>OPTIONS</select></label><label>Tìm trong mã và lời giải thích <input id="query" placeholder="Ví dụ tonKho hoặc nullptr"></label><span id="count"></span></div><h2>Từ vựng cần biết</h2><table><tbody>DICTIONARY</tbody></table><nav><ul>NAV</ul></nav>SECTIONS
<script>function filter(){let m=document.querySelector('#module').value,q=document.querySelector('#query').value.toLowerCase(),n=0;document.querySelectorAll('section').forEach(s=>{let allowed=m==='Tất cả'||s.dataset.module===m,visible=0;s.querySelectorAll('tbody tr').forEach(r=>{let show=allowed&&r.textContent.toLowerCase().includes(q);r.hidden=!show;if(show){visible++;n++}});s.hidden=!visible});document.querySelector('#count').textContent=n+' dòng đang hiển thị'}document.querySelector('#module').onchange=filter;document.querySelector('#query').oninput=filter;filter();</script></html>'''
    html = html.replace('OPTIONS',options).replace('DICTIONARY',dictionary).replace('NAV',nav).replace('SECTIONS',''.join(sections))
    (ROOT/'docs/GiaiThichTungDong.html').write_text(html,encoding='utf-8')
    (ROOT/'docs/MaNguon_SHA256.txt').write_text('\n'.join(hashes)+'\n',encoding='utf-8')
    print(f'Da chu giai {len(files)} file, {sum(len(p.read_text(encoding="utf-8").splitlines()) for p in files)} dong.')


if __name__ == '__main__': main()
