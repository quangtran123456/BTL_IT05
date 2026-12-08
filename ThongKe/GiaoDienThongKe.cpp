#include "GiaoDien.h"
#include <iomanip>
#include <sstream>

static HWND kieuTK;
static HWND tuTK;
static HWND denTK;
static HWND ketQuaTK;

void xuLyThongKe(int id)
{
    if (id != 300 && id != 301)
    {
        return;
    }
    int chon = id == 300 ? 0 : luaChon(kieuTK);
    if (id == 300)
    {
        SendMessageW(kieuTK, CB_SETCURSEL, 0, 0);
    }
    std::ostringstream out;
    long long a = 0;
    long long b = 0;
    int n = -1; // so ket qua; -1 nghia la muc nay khong in so ket qua
    switch (chon)
    {
        // Tinh tong, trung binh, dem
        case 0:
            out << "Tong doanh thu: " << tongDoanhThu(dsHoaDon) << " VND\n";
            break;
        case 1:
            out << "Tong ton kho: " << tongTonKho(dsSanPham) << '\n';
            break;
        case 2:
            out << "Trung binh moi hoa don: " << std::fixed
                << std::setprecision(2) << trungBinhHoaDon(dsHoaDon)
                << " VND\n";
            break;
        case 3:
            out << "So san pham: " << demSanPham(dsSanPham) << '\n';
            break;
        case 4:
            out << "So hoa don: " << demHoaDon(dsHoaDon) << '\n';
            break;
        // Tim lon nhat, nho nhat
        case 5:
            n = sanPhamGiaCucTri(dsSanPham, true, out);
            break;
        case 6:
            n = sanPhamGiaCucTri(dsSanPham, false, out);
            break;
        case 7:
            n = hoaDonCucTri(dsHoaDon, true, out);
            break;
        case 8:
            n = hoaDonCucTri(dsHoaDon, false, out);
            break;
        // Thong ke theo dieu kien
        case 9:
            if (!docSo(tuTK, 0, MAX_SO_LUONG, a))
            {
                return;
            }
            n = tonDuoiNguong(dsSanPham, (int)a, out);
            break;
        case 10:
            if (!chuoiHopLe(docO(tuTK)))
            {
                baoLoi("Nhap ten loai hang vao o A.");
                return;
            }
            n = sanPhamTheoLoai(dsSanPham, docO(tuTK), out);
            break;
        case 11:
            if (!docSo(tuTK, 0, MAX_DON_GIA, a) ||
                !docSo(denTK, 0, MAX_DON_GIA, b))
            {
                return;
            }
            if (a > b)
            {
                baoLoi("Gia A phai nho hon hoac bang gia B.");
                return;
            }
            n = giaTrongKhoang(dsSanPham, a, b, out);
            break;
        case 12:
            if (!docSo(tuTK, 0, 1000000000000000LL, a))
            {
                return;
            }
            n = hoaDonTrenNguong(dsHoaDon, a, out);
            break;
        case 13:
        {
            std::string tu = docO(tuTK);
            std::string den = docO(denTK);
            if (!ngayHopLe(tu) || !ngayHopLe(den) || khoaNgay(tu) > khoaNgay(den))
            {
                baoLoi("Nhap hai ngay dd/mm/yyyy, ngay A khong sau ngay B.");
                return;
            }
            out << "Doanh thu tu " << tu << " den " << den << ": "
                << doanhThuTheoNgay(dsHoaDon, tu, den) << " VND\n";
            break;
        }
        default:
            baoLoi("Hay chon noi dung thong ke.");
            return;
    }
    if (n >= 0)
    {
        out << "So ket qua: " << n << '\n';
    }
    // O EDIT nhieu dong cua Windows xuong dong bang cap ky tu CR LF.
    std::string chu;
    for (char c : out.str())
    {
        if (c == '\n')
        {
            chu += '\r';
        }
        chu += c;
    }
    dienO(ketQuaTK, chu);
}

void taoTrangThongKe(HWND trang)
{
    taoNhan(trang, L"CHỌN NỘI DUNG THỐNG KÊ", 18, 4, 600);
    kieuTK = taoDieuKhien(trang, L"COMBOBOX", L"", 310, 18, 35, 1004, 360,
                          CBS_DROPDOWNLIST | WS_TABSTOP | WS_VSCROLL);
    const wchar_t* noiDung[] = {L"1. Tổng doanh thu",
                                L"2. Tổng tồn kho",
                                L"3. Trung bình tiền một hóa đơn",
                                L"4. Đếm số sản phẩm",
                                L"5. Đếm số hóa đơn",
                                L"6. Sản phẩm có giá cao nhất",
                                L"7. Sản phẩm có giá thấp nhất",
                                L"8. Hóa đơn có tổng tiền lớn nhất",
                                L"9. Hóa đơn có tổng tiền nhỏ nhất",
                                L"10. Sản phẩm có tồn kho dưới A",
                                L"11. Sản phẩm thuộc loại A",
                                L"12. Sản phẩm có giá từ A đến B",
                                L"13. Hóa đơn có tổng tiền lớn hơn A",
                                L"14. Doanh thu từ ngày A đến ngày B"};
    for (int i = 0; i < 14; ++i)
    {
        themLuaChon(kieuTK, noiDung[i]);
    }
    taoNhan(trang, L"A  (số, loại hàng hoặc ngày dd/mm/yyyy)", 18, 85, 400);
    taoNhan(trang, L"B  (dùng cho khoảng giá hoặc ngày)", 420, 85, 400);
    tuTK = taoO(trang, 311, 18, 116, 380, 40);
    denTK = taoO(trang, 312, 420, 116, 380, 16);
    taoNut(trang, L"Xem kết quả", 301, 824, 114, 198);
    taoNhan(trang,
            L"Mục 1 đến 9 không cần nhập A, B. Mục 10 đến 14 là thống kê theo "
            L"điều kiện. Tiền tính bằng đồng.",
            18, 159, 1004);
    ketQuaTK = taoDieuKhien(trang, L"EDIT", L"", 313, 18, 197, 1004, 288,
                            WS_BORDER | WS_TABSTOP | ES_MULTILINE |
                                ES_READONLY | WS_VSCROLL | WS_HSCROLL |
                                ES_AUTOHSCROLL | ES_AUTOVSCROLL);
    SendMessageW(ketQuaTK, EM_SETLIMITTEXT, 0, 0);
    taoNhan(trang,
            L"Kết quả được tính từ danh sách liên kết đang dùng, gồm cả thay "
            L"đổi chưa lưu file.",
            18, 497, 1004);
    xuLyThongKe(300);
}
