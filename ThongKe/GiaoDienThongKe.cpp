#include "GiaoDien.h"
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
    long long tu = 0;
    long long den = 0;
    int n = 0;
    if (chon == 5 && !docSo(tuTK, 0, MAX_SO_LUONG, tu))
    {
        return;
    }
    if (chon == 7 && (!docSo(tuTK, 0, MAX_DON_GIA, tu) ||
                      !docSo(denTK, 0, MAX_DON_GIA, den)))
    {
        return;
    }
    if (chon == 8 && !docSo(tuTK, 0, MAX_TONG_HD, tu))
    {
        return;
    }
    switch (chon)
    {
        case 0:
            inThongKeTongHop(dsSanPham, dsHoaDon, out);
            break;
        case 1:
            n = sanPhamGiaCucTri(dsSanPham, true, out);
            break;
        case 2:
            n = sanPhamGiaCucTri(dsSanPham, false, out);
            break;
        case 3:
            n = hoaDonCucTri(dsHoaDon, true, out);
            break;
        case 4:
            n = hoaDonCucTri(dsHoaDon, false, out);
            break;
        case 5:
            n = tonDuoiNguong(dsSanPham, static_cast<int>(tu), out);
            break;
        case 6:
            n = hetHang(dsSanPham, out);
            break;
        case 7:
            n = giaTrongKhoang(dsSanPham, tu, den, out);
            if (n < 0)
            {
                baoLoi("Gia tu phai nho hon hoac bang gia den.");
                return;
            }
            break;
        case 8:
            n = hoaDonTrenNguong(dsHoaDon, tu, out);
            break;
        case 9:
            if (!doanhThuTheoNgay(dsHoaDon, docO(tuTK), docO(denTK), tu))
            {
                baoLoi("Nhap hai ngay dung dd/mm/yyyy, ngay tu khong sau ngay "
                       "den.");
                return;
            }
            out << "Doanh thu: " << tu << " VND\n";
            break;
    }
    if (chon >= 1 && chon <= 8)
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
                          CBS_DROPDOWNLIST | WS_TABSTOP);
    const wchar_t* noiDung[] = {L"Tổng hợp 5 giá trị: doanh thu, tồn, trung "
                                L"bình, số sản phẩm, số hóa đơn",
                                L"Sản phẩm có giá cao nhất",
                                L"Sản phẩm có giá thấp nhất",
                                L"Hóa đơn có tổng tiền lớn nhất",
                                L"Hóa đơn có tổng tiền nhỏ nhất",
                                L"Sản phẩm có tồn kho dưới ngưỡng A",
                                L"Sản phẩm đã hết hàng",
                                L"Sản phẩm có giá từ A đến B",
                                L"Hóa đơn có tổng tiền lớn hơn A",
                                L"Doanh thu từ ngày A đến ngày B"};
    for (int i = 0; i < 10; ++i)
    {
        themLuaChon(kieuTK, noiDung[i]);
    }
    taoNhan(trang, L"A  (số hoặc ngày dd/mm/yyyy)", 18, 85, 360);
    taoNhan(trang, L"B  (dùng cho khoảng giá hoặc ngày)", 420, 85, 400);
    tuTK = taoO(trang, 311, 18, 116, 380, 16);
    denTK = taoO(trang, 312, 420, 116, 380, 16);
    taoNut(trang, L"Xem kết quả", 301, 824, 114, 198);
    taoNhan(trang,
            L"Tổng hợp, cực trị và hết hàng không cần nhập A hoặc B. Tiền tính "
            L"bằng đồng.",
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
