#include "GiaoDien.h"

static HWND bangSP;
static HWND timSP;
static HWND kieuTimSP;
static HWND tieuChiSP;
static HWND thuTuSP;
static HWND demSP;
static HWND cacOSP[6];
static std::string maCuSP;
static bool dangLocSP = false;

static void xoaOSanPham()
{
    maCuSP.clear();
    ListView_SetItemState(bangSP, -1, 0, LVIS_SELECTED | LVIS_FOCUSED);
    for (int i = 0; i < 6; ++i)
    {
        dienO(cacOSP[i], "");
    }
}

static void dienSanPham(const SanPham& sp)
{
    maCuSP = sp.ma;
    dienO(cacOSP[0], sp.ma);
    dienO(cacOSP[1], sp.ten);
    dienO(cacOSP[2], sp.loai);
    dienO(cacOSP[3], sp.donVi);
    dienO(cacOSP[4], std::to_string(sp.donGia));
    dienO(cacOSP[5], std::to_string(sp.tonKho));
}

void napBangSanPham()
{
    ListView_DeleteAllItems(bangSP);
    int dong = 0;
    int dongCu = -1;
    std::string tuKhoa = docO(timSP);
    for (NodeSanPham* p = dsSanPham.head; p; p = p->next)
    {
        const SanPham& sp = p->data;
        if (dangLocSP && !sanPhamKhop(sp, luaChon(kieuTimSP), tuKhoa))
        {
            continue;
        }
        datO(bangSP, dong, 0, sp.ma);
        datO(bangSP, dong, 1, sp.ten);
        datO(bangSP, dong, 2, sp.loai);
        datO(bangSP, dong, 3, sp.donVi);
        datO(bangSP, dong, 4, std::to_string(sp.donGia));
        datO(bangSP, dong, 5, std::to_string(sp.tonKho));
        if (sp.ma == maCuSP)
        {
            dongCu = dong;
        }
        ++dong;
    }
    if (dongCu >= 0)
    {
        // Kho co the vua doi sau khi ghi hoa don; khong giu so ton cu tren o.
        NodeSanPham* p = timSanPham(dsSanPham, maCuSP);
        dienSanPham(p->data);
        ListView_SetItemState(bangSP, dongCu, LVIS_SELECTED, LVIS_SELECTED);
    }
    else if (!maCuSP.empty())
    {
        xoaOSanPham();
    }
    dienO(demSP, "Dang hien: " + std::to_string(dong) + " / " +
                     std::to_string(demSanPham(dsSanPham)) + " san pham");
}

void chonSanPham()
{
    NodeSanPham* p = timSanPham(dsSanPham, maDongChon(bangSP));
    if (!p)
    {
        return;
    }
    dienSanPham(p->data);
}

void xuLySanPham(int id)
{
    if (id == 100)
    {
        if (!chuoiHopLe(docO(timSP)))
        {
            baoLoi("Hay nhap ma hoac ten can tim.");
            return;
        }
        dangLocSP = true;
        napBangSanPham();
        return;
    }
    if (id == 101)
    {
        dangLocSP = false;
        dienO(timSP, "");
        napBangSanPham();
        return;
    }
    if (id == 102)
    {
        sapXepSanPham(dsSanPham, luaChon(tieuChiSP) + 1, luaChon(thuTuSP) == 0);
        napBangSanPham();
        baoDaSua(
            L"Đã sắp xếp bằng Selection Sort. Bấm Lưu dữ liệu để lưu thứ tự.");
        return;
    }
    if (id == 103)
    {
        xoaOSanPham();
        SetFocus(cacOSP[0]);
        return;
    }
    std::string loi;
    if (id == 106)
    {
        if (maCuSP.empty())
        {
            baoLoi("Chon san pham trong bang truoc khi xoa.");
            return;
        }
        if (!hoi(L"Xóa sản phẩm đang chọn?"))
        {
            return;
        }
        if (!xoaSanPham(dsSanPham, dsHoaDon, maCuSP, loi))
        {
            baoLoi(loi);
            return;
        }
    }
    else if (id == 104 || id == 105)
    {
        if (id == 105 && maCuSP.empty())
        {
            baoLoi("Chon san pham trong bang truoc khi sua.");
            return;
        }
        SanPham sp;
        sp.ma = docO(cacOSP[0]);
        sp.ten = docO(cacOSP[1]);
        sp.loai = docO(cacOSP[2]);
        sp.donVi = docO(cacOSP[3]);
        long long ton;
        if (!docSo(cacOSP[4], 1, MAX_DON_GIA, sp.donGia) ||
            !docSo(cacOSP[5], 0, MAX_SO_LUONG, ton))
        {
            return;
        }
        sp.tonKho = static_cast<int>(ton);
        bool thanhCong;
        if (id == 104)
        {
            thanhCong = themSanPham(dsSanPham, sp, loi);
        }
        else
        {
            thanhCong = suaSanPham(dsSanPham, dsHoaDon, maCuSP, sp, loi);
        }
        if (!thanhCong)
        {
            baoLoi(loi);
            return;
        }
    }
    else
    {
        return;
    }
    dangLocSP = false;
    napBangSanPham();
    xoaOSanPham();
    baoDaSua(L"Đã cập nhật sản phẩm. Bấm Lưu dữ liệu để ghi vào file.");
}

void taoTrangSanPham(HWND trang)
{
    kieuTimSP = taoDieuKhien(trang, L"COMBOBOX", L"", 111, 18, 4, 120, 140,
                             CBS_DROPDOWNLIST | WS_TABSTOP);
    themLuaChon(kieuTimSP, L"Tìm theo mã");
    themLuaChon(kieuTimSP, L"Tìm theo tên");
    timSP = taoO(trang, 110, 148, 4, 270, 80);
    taoNut(trang, L"Tìm", 100, 428, 4, 80);
    taoNut(trang, L"Hiện tất cả", 101, 518, 4, 155);
    tieuChiSP = taoDieuKhien(trang, L"COMBOBOX", L"", 112, 18, 48, 210, 180,
                             CBS_DROPDOWNLIST | WS_TABSTOP);
    themLuaChon(tieuChiSP, L"Sắp xếp theo mã");
    themLuaChon(tieuChiSP, L"Sắp xếp theo tên");
    themLuaChon(tieuChiSP, L"Sắp xếp theo giá");
    themLuaChon(tieuChiSP, L"Sắp xếp theo tồn kho");
    thuTuSP = taoDieuKhien(trang, L"COMBOBOX", L"", 113, 240, 48, 125, 120,
                           CBS_DROPDOWNLIST | WS_TABSTOP);
    themLuaChon(thuTuSP, L"Tăng dần");
    themLuaChon(thuTuSP, L"Giảm dần");
    taoNut(trang, L"Sắp xếp", 102, 378, 46, 130);
    bangSP = taoBang(trang, 150, 18, 94, 655, 391);
    themCot(bangSP, 0, L"Mã", 75);
    themCot(bangSP, 1, L"Tên sản phẩm", 180);
    themCot(bangSP, 2, L"Loại", 120);
    themCot(bangSP, 3, L"Đơn vị", 75);
    themCot(bangSP, 4, L"Giá (đ)", 105);
    themCot(bangSP, 5, L"Tồn kho", 95);
    demSP = taoNhan(trang, L"", 18, 497, 650);
    taoNhan(trang, L"THÔNG TIN SẢN PHẨM", 704, 4, 310);
    const wchar_t* nhan[] = {L"Mã sản phẩm", L"Tên sản phẩm",   L"Loại hàng",
                             L"Đơn vị tính", L"Đơn giá (đồng)", L"Tồn kho"};
    const int gioiHan[] = {20, 80, 40, 20, 10, 7};
    for (int i = 0; i < 6; ++i)
    {
        taoNhan(trang, nhan[i], 704, 40 + i * 60, 310);
        cacOSP[i] = taoO(trang, 120 + i, 704, 64 + i * 60, 318, gioiHan[i]);
    }
    taoNut(trang, L"Nhập mới", 103, 704, 418, 150);
    taoNut(trang, L"Thêm", 104, 872, 418, 150);
    taoNut(trang, L"Sửa đã chọn", 105, 704, 462, 150);
    taoNut(trang, L"Xóa đã chọn", 106, 872, 462, 150);
    napBangSanPham();
}
