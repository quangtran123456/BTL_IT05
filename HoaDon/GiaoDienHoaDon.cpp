#include "GiaoDien.h"
#include <cstdio>

static HWND bangHD;
static HWND bangNhap;
static HWND maHD;
static HWND ngayHD;
static HWND chonSP;
static HWND soLuongHD;
static HWND tongHD;
static HWND timHD;
static HWND kieuTimHD;
static HoaDon banNhap;
static std::string maCuHD;
static bool dangLocHD = false;
static bool daSuaNhap = false;

bool coNhapHoaDon()
{
    NodeHoaDon* cu = timHoaDon(dsHoaDon, maCuHD);
    if (cu)
    {
        return daSuaNhap || docO(maHD) != cu->data.ma ||
               docO(ngayHD) != cu->data.ngay;
    }
    return daSuaNhap || !docO(maHD).empty();
}

static void napChiTiet()
{
    ListView_DeleteAllItems(bangNhap);
    int dong = 0;
    for (NodeChiTiet* p = banNhap.chiTiet; p; p = p->next)
    {
        const ChiTietHoaDon& ct = p->data;
        datO(bangNhap, dong, 0, ct.maSP);
        datO(bangNhap, dong, 1, ct.tenSP);
        datO(bangNhap, dong, 2, std::to_string(ct.donGia));
        datO(bangNhap, dong, 3, std::to_string(ct.soLuong));
        datO(bangNhap, dong, 4, std::to_string(ct.donGia * ct.soLuong));
        ++dong;
    }
    dienO(tongHD,
          "Tong hoa don: " + std::to_string(banNhap.tongTien) + " dong");
}

void boNhapHoaDon()
{
    giaiPhongChiTiet(banNhap);
    maCuHD.clear();
    banNhap.ma.clear();
    banNhap.ngay.clear();
    daSuaNhap = false;
    if (maHD)
    {
        dienO(maHD, "");
        SYSTEMTIME ngay;
        GetLocalTime(&ngay);
        char chu[16];
        std::snprintf(chu, sizeof(chu), "%02d/%02d/%04d", ngay.wDay,
                      ngay.wMonth, ngay.wYear);
        dienO(ngayHD, chu);
        dienO(soLuongHD, "1");
        napChiTiet();
    }
}

void napChonSanPham()
{
    SendMessageW(chonSP, CB_RESETCONTENT, 0, 0);
    for (NodeSanPham* p = dsSanPham.head; p; p = p->next)
    {
        std::string dong = p->data.ma + " | " + p->data.ten +
                           " | Ton: " + std::to_string(p->data.tonKho);
        themLuaChon(chonSP, sangRong(dong).c_str());
    }
}

void napBangHoaDon()
{
    ListView_DeleteAllItems(bangHD);
    int dong = 0;
    std::string tu = docO(timHD);
    for (NodeHoaDon* p = dsHoaDon.head; p; p = p->next)
    {
        if (dangLocHD && ((luaChon(kieuTimHD) == 0 && p->data.ma != tu) ||
                          (luaChon(kieuTimHD) == 1 && p->data.ngay != tu)))
        {
            continue;
        }
        datO(bangHD, dong, 0, p->data.ma);
        datO(bangHD, dong, 1, p->data.ngay);
        datO(bangHD, dong, 2, std::to_string(p->data.tongTien));
        ++dong;
    }
}

void chonHoaDon()
{
    std::string ma = maDongChon(bangHD);
    NodeHoaDon* p = timHoaDon(dsHoaDon, ma);
    if (!p)
    {
        return;
    }
    if (coNhapHoaDon() && !hoi(L"Bỏ bản nháp chưa ghi để xem hóa đơn đã chọn?"))
    {
        return;
    }
    boNhapHoaDon();
    maCuHD = ma;
    dienO(maHD, p->data.ma);
    dienO(ngayHD, p->data.ngay);
    std::string loi;
    for (NodeChiTiet* q = p->data.chiTiet; q; q = q->next)
    {
        // Sao chep tung node; khong dung chung con tro voi hoa don goc.
        themDong(banNhap, dsSanPham, q->data.maSP, q->data.soLuong, loi,
                 &p->data);
    }
    napChiTiet();
}

void chonDongHoaDon()
{
    std::string ma = maDongChon(bangNhap);
    NodeChiTiet* dong = timChiTiet(banNhap, ma);
    if (!dong)
    {
        return;
    }
    int i = 0;
    for (NodeSanPham* p = dsSanPham.head; p; p = p->next)
    {
        if (p->data.ma == ma)
        {
            SendMessageW(chonSP, CB_SETCURSEL, i, 0);
            dienO(soLuongHD, std::to_string(dong->data.soLuong));
            return;
        }
        ++i;
    }
}

void xuLyHoaDon(int id)
{
    std::string loi;
    if (id == 200)
    {
        if (!chuoiHopLe(docO(timHD), 20) ||
            (luaChon(kieuTimHD) == 1 && !ngayHopLe(docO(timHD))))
        {
            baoLoi("Nhap ma hoac ngay hop le dd/mm/yyyy.");
            return;
        }
        dangLocHD = true;
        napBangHoaDon();
        return;
    }
    if (id == 201)
    {
        dangLocHD = false;
        dienO(timHD, "");
        napBangHoaDon();
        return;
    }
    if (id == 202)
    {
        if (!coNhapHoaDon() || hoi(L"Bỏ bản nháp để lập hóa đơn mới?"))
        {
            boNhapHoaDon();
            SetFocus(maHD);
        }
        return;
    }
    if (id == 203)
    {
        int chon = luaChon(chonSP);
        NodeSanPham* sp = dsSanPham.head;
        for (int i = 0; sp && i < chon; ++i)
        {
            sp = sp->next;
        }
        long long so;
        if (chon < 0 || !sp)
        {
            baoLoi("Chua co san pham de ban.");
            return;
        }
        if (!docSo(soLuongHD, 1, MAX_SO_LUONG, so))
        {
            return;
        }
        NodeHoaDon* cu = timHoaDon(dsHoaDon, maCuHD);
        const HoaDon* hoaDonCu = cu ? &cu->data : nullptr;
        if (!themDong(banNhap, dsSanPham, sp->data.ma, static_cast<int>(so),
                      loi, hoaDonCu))
        {
            baoLoi(loi);
            return;
        }
        daSuaNhap = true;
        napChiTiet();
        return;
    }
    if (id == 204)
    {
        std::string ma = maDongChon(bangNhap);
        NodeChiTiet* p = banNhap.chiTiet;
        NodeChiTiet* truoc = nullptr;
        while (p && p->data.maSP != ma)
        {
            truoc = p;
            p = p->next;
        }
        if (!p)
        {
            baoLoi("Chon dong hang trong bang chi tiet de bo.");
            return;
        }
        banNhap.tongTien -= p->data.donGia * p->data.soLuong;
        if (truoc)
        {
            truoc->next = p->next;
        }
        else
        {
            banNhap.chiTiet = p->next;
        }
        delete p;
        daSuaNhap = true;
        napChiTiet();
        return;
    }
    if (id == 205 || id == 206)
    {
        if (id == 206 && maCuHD.empty())
        {
            baoLoi("Chon hoa don trong bang truoc khi sua.");
            return;
        }
        if (id == 205 && !maCuHD.empty())
        {
            baoLoi("Bam Nhap moi de lap hoa don moi; bam Sua HD de sua hoa don "
                   "dang xem.");
            return;
        }
        banNhap.ma = docO(maHD);
        banNhap.ngay = docO(ngayHD);
        bool thanhCong;
        if (id == 205)
        {
            thanhCong = themHoaDon(dsHoaDon, dsSanPham, banNhap, loi);
        }
        else
        {
            thanhCong = suaHoaDon(dsHoaDon, dsSanPham, maCuHD, banNhap, loi);
        }
        if (!thanhCong)
        {
            baoLoi(loi);
            return;
        }
    }
    else if (id == 207)
    {
        if (maCuHD.empty())
        {
            baoLoi("Chon hoa don trong bang truoc khi xoa.");
            return;
        }
        if (!hoi(L"Hủy hóa đơn đang xem và hoàn toàn bộ hàng về kho?"))
        {
            return;
        }
        if (!xoaHoaDon(dsHoaDon, dsSanPham, maCuHD, loi))
        {
            baoLoi(loi);
            return;
        }
    }
    else
    {
        return;
    }
    boNhapHoaDon();
    dangLocHD = false;
    napBangHoaDon();
    napChonSanPham();
    baoDaSua(L"Đã ghi hóa đơn và cập nhật kho. Bấm Lưu dữ liệu để ghi file.");
}

void taoTrangHoaDon(HWND trang)
{
    kieuTimHD = taoDieuKhien(trang, L"COMBOBOX", L"", 0, 18, 4, 118, 140,
                             CBS_DROPDOWNLIST | WS_TABSTOP);
    themLuaChon(kieuTimHD, L"Tìm mã HD");
    themLuaChon(kieuTimHD, L"Tìm ngày");
    timHD = taoO(trang, 210, 146, 4, 246, 20);
    taoNut(trang, L"Tìm", 200, 18, 45, 118);
    taoNut(trang, L"Hiện tất cả", 201, 146, 45, 246);
    bangHD = taoBang(trang, 250, 18, 94, 374, 391);
    themCot(bangHD, 0, L"Mã HD", 88);
    themCot(bangHD, 1, L"Ngày bán", 124);
    themCot(bangHD, 2, L"Tổng tiền (đ)", 156);
    taoNhan(trang, L"Chọn hóa đơn để xem chi tiết bên phải.", 18, 497, 380);
    taoNhan(trang, L"Mã hóa đơn", 420, 4, 240);
    taoNhan(trang, L"Ngày bán dd/mm/yyyy", 710, 4, 300);
    maHD = taoO(trang, 211, 420, 30, 270, 20);
    ngayHD = taoO(trang, 212, 710, 30, 312, 10);
    taoNhan(trang, L"Chọn sản phẩm", 420, 72, 400);
    taoNhan(trang, L"Số lượng", 846, 72, 176);
    chonSP = taoDieuKhien(trang, L"COMBOBOX", L"", 213, 420, 100, 410, 240,
                          CBS_DROPDOWNLIST | WS_TABSTOP | WS_VSCROLL);
    soLuongHD = taoO(trang, 214, 846, 100, 176, 7);
    taoNut(trang, L"Thêm dòng hàng", 203, 420, 146, 195);
    taoNut(trang, L"Bỏ dòng đã chọn", 204, 630, 146, 195);
    bangNhap = taoBang(trang, 251, 420, 192, 602, 214);
    themCot(bangNhap, 0, L"Mã SP", 75);
    themCot(bangNhap, 1, L"Tên sản phẩm", 176);
    themCot(bangNhap, 2, L"Giá bán (đ)", 112);
    themCot(bangNhap, 3, L"SL", 55);
    themCot(bangNhap, 4, L"Thành tiền (đ)", 176);
    tongHD = taoNhan(trang, L"", 420, 418, 602);
    taoNut(trang, L"Nhập mới", 202, 420, 458, 130);
    taoNut(trang, L"Thêm HD", 205, 562, 458, 140);
    taoNut(trang, L"Sửa HD", 206, 714, 458, 140);
    taoNut(trang, L"Hủy HD và hoàn kho", 207, 866, 458, 156);
    taoNhan(trang, L"Nháp chưa trừ kho. Đổi số lượng: bỏ dòng rồi thêm lại.",
            420, 500, 602);
    napBangHoaDon();
    napChonSanPham();
    boNhapHoaDon();
}
