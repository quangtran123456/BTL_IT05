#include "HoaDon.h"
#include "TienIch.h"
#include <iostream>
#include <iomanip>

NodeHoaDon* timHoaDon(const DanhSachHoaDon& ds, const std::string& ma)
{
    for (NodeHoaDon* p = ds.head; p; p = p->next)
    {
        if (p->data.ma == ma)
        {
            return p;
        }
    }
    return nullptr;
}

NodeChiTiet* timChiTiet(const HoaDon& hd, const std::string& maSP)
{
    for (NodeChiTiet* p = hd.chiTiet; p; p = p->next)
    {
        if (p->data.maSP == maSP)
        {
            return p;
        }
    }
    return nullptr;
}

int demHoaDon(const DanhSachHoaDon& ds)
{
    int n = 0;
    for (NodeHoaDon* p = ds.head; p; p = p->next)
    {
        ++n;
    }
    return n;
}

bool daDuocBan(const DanhSachHoaDon& ds, const std::string& maSP)
{
    for (NodeHoaDon* p = ds.head; p; p = p->next)
    {
        if (timChiTiet(p->data, maSP))
        {
            return true;
        }
    }
    return false;
}

bool themDong(HoaDon& nhap, const DanhSachSanPham& sp, const std::string& maSP,
              int soLuong, std::string& loi, const HoaDon* cu)
{
    loi.clear();
    NodeSanPham* p = timSanPham(sp, maSP);
    if (!p)
    {
        loi = "Khong co ma san pham nay.";
        return false;
    }
    if (soLuong <= 0 || soLuong > MAX_SO_LUONG)
    {
        loi = "So luong khong hop le.";
        return false;
    }
    if (timChiTiet(nhap, maSP))
    {
        loi = "Mot san pham chi nhap mot dong.";
        return false;
    }
    int n = 0;
    for (NodeChiTiet* q = nhap.chiTiet; q; q = q->next)
    {
        ++n;
    }
    if (n >= MAX_DOI_TUONG)
    {
        loi = "Qua nhieu dong chi tiet.";
        return false;
    }
    ChiTietHoaDon ct;
    ct.maSP = maSP;
    ct.tenSP = p->data.ten;
    ct.donGia = p->data.donGia;
    if (cu != nullptr)
    {
        NodeChiTiet* dongCu = timChiTiet(*cu, maSP);
        if (dongCu != nullptr)
        {
            ct.tenSP = dongCu->data.tenSP;
            ct.donGia = dongCu->data.donGia;
        }
    }
    ct.soLuong = soLuong;
    long long tien = ct.donGia * soLuong;
    if (tien > MAX_TONG_HD - nhap.tongTien)
    {
        loi = "Tong hoa don vuot gioi han.";
        return false;
    }
    NodeChiTiet* node = new NodeChiTiet{ct, nullptr};
    if (!nhap.chiTiet)
    {
        nhap.chiTiet = node;
    }
    else
    {
        NodeChiTiet* q = nhap.chiTiet;
        while (q->next)
        {
            q = q->next;
        }
        q->next = node;
    }
    nhap.tongTien += tien;
    return true;
}

bool hoaDonHopLe(const HoaDon& hd, const DanhSachSanPham& sp, std::string& loi)
{
    loi.clear();
    if (!maHopLe(hd.ma) || !ngayHopLe(hd.ngay) || !hd.chiTiet)
    {
        loi = "Ma, ngay hoac danh sach chi tiet khong hop le.";
        return false;
    }
    long long tong = 0;
    int n = 0;
    for (NodeChiTiet* p = hd.chiTiet; p; p = p->next)
    {
        const ChiTietHoaDon& ct = p->data;
        if (++n > MAX_DOI_TUONG || !timSanPham(sp, ct.maSP) ||
            !chuoiHopLe(ct.tenSP) || ct.donGia <= 0 ||
            ct.donGia > MAX_DON_GIA || ct.soLuong <= 0 ||
            ct.soLuong > MAX_SO_LUONG)
        {
            loi = "Chi tiet hoa don khong hop le.";
            return false;
        }
        for (NodeChiTiet* q = p->next; q; q = q->next)
        {
            if (q->data.maSP == ct.maSP)
            {
                loi = "Trung san pham trong hoa don.";
                return false;
            }
        }
        long long tien = ct.donGia * ct.soLuong;
        if (tien > MAX_TONG_HD - tong)
        {
            loi = "Tong hoa don vuot gioi han.";
            return false;
        }
        tong += tien;
    }
    if (tong != hd.tongTien)
    {
        loi = "Tong tien khong khop chi tiet.";
        return false;
    }
    return true;
}

// Khong co hoa don hoac khong co dong san pham thi so luong la 0.
static int soLuongTrongHoaDon(const HoaDon* hd, const std::string& maSP)
{
    if (hd == nullptr)
    {
        return 0;
    }
    NodeChiTiet* dong = timChiTiet(*hd, maSP);
    if (dong == nullptr)
    {
        return 0;
    }
    return dong->data.soLuong;
}

// Kho sau thay doi = kho hien tai + luong cu - luong moi.
// Kiem tra TAT CA san pham truoc. Chua thay doi du lieu trong vong lap nay.
static bool kiemTraKho(const DanhSachSanPham& sp, const HoaDon* cu,
                       const HoaDon* moi, std::string& loi)
{
    for (NodeSanPham* p = sp.head; p; p = p->next)
    {
        int soLuongCu = soLuongTrongHoaDon(cu, p->data.ma);
        int soLuongMoi = soLuongTrongHoaDon(moi, p->data.ma);
        long long tonMoi =
            static_cast<long long>(p->data.tonKho) + soLuongCu - soLuongMoi;
        if (tonMoi < 0 || tonMoi > MAX_SO_LUONG)
        {
            loi = "Khong du hang hoac hoan kho vuot gioi han: " + p->data.ma;
            return false;
        }
    }
    return true;
}

static void capNhatKho(DanhSachSanPham& sp, const HoaDon* cu, const HoaDon* moi)
{
    for (NodeSanPham* p = sp.head; p; p = p->next)
    {
        int soLuongCu = soLuongTrongHoaDon(cu, p->data.ma);
        int soLuongMoi = soLuongTrongHoaDon(moi, p->data.ma);
        p->data.tonKho = p->data.tonKho + soLuongCu - soLuongMoi;
    }
}

bool themHoaDon(DanhSachHoaDon& ds, DanhSachSanPham& sp, HoaDon& nhap,
                std::string& loi)
{
    loi.clear();
    if (timHoaDon(ds, nhap.ma))
    {
        loi = "Trung ma hoa don.";
        return false;
    }
    if (demHoaDon(ds) >= MAX_DOI_TUONG)
    {
        loi = "Danh sach hoa don da day.";
        return false;
    }
    if (!hoaDonHopLe(nhap, sp, loi) || !kiemTraKho(sp, nullptr, &nhap, loi))
    {
        return false;
    }
    NodeHoaDon* node = new NodeHoaDon{nhap, nullptr};
    capNhatKho(sp, nullptr, &nhap);
    if (!ds.head)
    {
        ds.head = node;
    }
    else
    {
        NodeHoaDon* p = ds.head;
        while (p->next)
        {
            p = p->next;
        }
        p->next = node;
    }
    nhap.chiTiet = nullptr;
    nhap.tongTien = 0;
    return true;
}

bool suaHoaDon(DanhSachHoaDon& ds, DanhSachSanPham& sp, const std::string& maCu,
               HoaDon& nhap, std::string& loi)
{
    loi.clear();
    NodeHoaDon* p = timHoaDon(ds, maCu);
    if (!p)
    {
        loi = "Khong tim thay hoa don.";
        return false;
    }
    if (nhap.chiTiet == p->data.chiTiet)
    {
        loi = "Can tao ban nhap doc lap.";
        return false;
    }
    if (nhap.ma != maCu && timHoaDon(ds, nhap.ma))
    {
        loi = "Trung ma hoa don.";
        return false;
    }
    if (!hoaDonHopLe(nhap, sp, loi))
    {
        return false;
    }
    for (NodeChiTiet* q = nhap.chiTiet; q; q = q->next)
    {
        NodeChiTiet* cu = timChiTiet(p->data, q->data.maSP);
        if (cu && (cu->data.donGia != q->data.donGia ||
                   cu->data.tenSP != q->data.tenSP))
        {
            loi = "Phai giu ten va gia ban cu cua dong da co.";
            return false;
        }
    }
    if (!kiemTraKho(sp, &p->data, &nhap, loi))
    {
        return false;
    }
    capNhatKho(sp, &p->data, &nhap);
    giaiPhongChiTiet(p->data);
    p->data = nhap;
    nhap.chiTiet = nullptr;
    nhap.tongTien = 0;
    return true;
}

bool xoaHoaDon(DanhSachHoaDon& ds, DanhSachSanPham& sp, const std::string& ma,
               std::string& loi)
{
    loi.clear();
    NodeHoaDon* p = ds.head;
    NodeHoaDon* truoc = nullptr;
    while (p && p->data.ma != ma)
    {
        truoc = p;
        p = p->next;
    }
    if (!p)
    {
        loi = "Khong tim thay hoa don.";
        return false;
    }
    if (!kiemTraKho(sp, &p->data, nullptr, loi))
    {
        return false;
    }
    capNhatKho(sp, &p->data, nullptr);
    if (truoc)
    {
        truoc->next = p->next;
    }
    else
    {
        ds.head = p->next;
    }
    giaiPhongChiTiet(p->data);
    delete p;
    return true;
}

void inHoaDon(const HoaDon& hd)
{
    std::cout << "Hoa don " << hd.ma << " | " << hd.ngay << '\n';
    for (NodeChiTiet* p = hd.chiTiet; p; p = p->next)
    {
        std::cout << "  " << p->data.maSP << " | " << p->data.tenSP << " | "
                  << p->data.soLuong << " x " << p->data.donGia << " = "
                  << p->data.soLuong * p->data.donGia << '\n';
    }
    std::cout << "Tong tien: " << hd.tongTien << " VND\n";
}

void inDanhSachHoaDon(const DanhSachHoaDon& ds)
{
    if (!ds.head)
    {
        std::cout << "Danh sach hoa don rong.\n";
    }
    for (NodeHoaDon* p = ds.head; p; p = p->next)
    {
        inHoaDon(p->data);
    }
}

int timTheoNgay(const DanhSachHoaDon& ds, const std::string& ngay)
{
    int n = 0;
    if (!ngayHopLe(ngay))
    {
        return 0;
    }
    for (NodeHoaDon* p = ds.head; p; p = p->next)
    {
        if (p->data.ngay == ngay)
        {
            inHoaDon(p->data);
            ++n;
        }
    }
    return n;
}

void giaiPhongChiTiet(HoaDon& hd)
{
    while (hd.chiTiet)
    {
        NodeChiTiet* p = hd.chiTiet;
        hd.chiTiet = p->next;
        delete p;
    }
    hd.tongTien = 0;
}

void giaiPhongHoaDon(DanhSachHoaDon& ds)
{
    while (ds.head)
    {
        NodeHoaDon* p = ds.head;
        ds.head = p->next;
        giaiPhongChiTiet(p->data);
        delete p;
    }
}

static void nhapHoaDon(HoaDon& nhap, const DanhSachSanPham& sp,
                       const HoaDon* cu)
{
    nhap.ma = nhapChuoi("Ma hoa don: ");
    nhap.ngay = nhapChuoi("Ngay dd/mm/yyyy: ");
    int n = static_cast<int>(nhapSo("So dong san pham: ", 1, MAX_DOI_TUONG));
    for (int i = 0; i < n;)
    {
        std::string ma = nhapChuoi("Ma san pham (0 de huy ca hoa don): ");
        if (ma == "0")
        {
            giaiPhongChiTiet(nhap);
            return;
        }
        int sl = static_cast<int>(nhapSo("So luong: ", 1, MAX_SO_LUONG));
        std::string loi;
        if (themDong(nhap, sp, ma, sl, loi, cu))
        {
            ++i;
        }
        else
        {
            std::cout << loi << '\n';
        }
    }
}

void menuHoaDon(DanhSachHoaDon& ds, DanhSachSanPham& sp)
{
    while (true)
    {
        std::cout << "\nHOA DON\n";
        std::cout << "1. Nhap nhieu hoa don\n";
        std::cout << "2. In danh sach\n";
        std::cout << "3. Them\n";
        std::cout << "4. Sua toan bo noi dung\n";
        std::cout << "5. Xoa va hoan kho\n";
        std::cout << "6. Tim ma\n";
        std::cout << "7. Tim ngay\n";
        std::cout << "0. Quay lai\n";
        int c = static_cast<int>(nhapSo("Chon: ", 0, 7));
        if (!c)
        {
            return;
        }
        if (c == 1 || c == 3 || c == 4)
        {
            if (!sp.head)
            {
                std::cout << "Can nhap san pham truoc.\n";
                continue;
            }
            std::string maCu;
            NodeHoaDon* cu = nullptr;
            if (c == 4)
            {
                maCu = nhapChuoi("Ma hoa don can sua: ");
                cu = timHoaDon(ds, maCu);
                if (!cu)
                {
                    std::cout << "Khong tim thay.\n";
                    continue;
                }
            }
            int n = c == 1 ? static_cast<int>(nhapSo(
                                 "So hoa don nhap them: ", 1, MAX_DOI_TUONG))
                           : 1;
            for (int i = 0; i < n; ++i)
            {
                HoaDon nhap;
                try
                {
                    nhapHoaDon(nhap, sp, cu ? &cu->data : nullptr);
                }
                catch (...)
                {
                    giaiPhongChiTiet(nhap);
                    throw;
                }
                if (!nhap.chiTiet)
                {
                    std::cout << "Da huy.\n";
                    continue;
                }
                std::string loi;
                bool ok = c == 4 ? suaHoaDon(ds, sp, maCu, nhap, loi)
                                 : themHoaDon(ds, sp, nhap, loi);
                std::cout << (ok ? "Da ghi nhan hoa don." : loi) << '\n';
                giaiPhongChiTiet(nhap);
            }
        }
        if (c == 2)
        {
            inDanhSachHoaDon(ds);
        }
        if (c == 5)
        {
            std::string ma = nhapChuoi("Ma hoa don can xoa: "), loi;
            std::cout << (xoaHoaDon(ds, sp, ma, loi) ? "Da xoa va hoan kho."
                                                     : loi)
                      << '\n';
        }
        if (c == 6)
        {
            NodeHoaDon* p = timHoaDon(ds, nhapChuoi("Ma can tim: "));
            if (p)
            {
                inHoaDon(p->data);
            }
            else
            {
                std::cout << "Khong tim thay.\n";
            }
        }
        if (c == 7)
        {
            std::string ngay = nhapChuoi("Ngay dd/mm/yyyy: ");
            if (!ngayHopLe(ngay))
            {
                std::cout << "Ngay khong hop le.\n";
            }
            else if (!timTheoNgay(ds, ngay))
            {
                std::cout << "Khong tim thay.\n";
            }
        }
    }
}

bool docHoaDon(std::istream& in, DanhSachHoaDon& ds, const DanhSachSanPham& sp,
               std::string& loi)
{
    std::string nhan;
    int n;
    if (!(in >> nhan >> n) || nhan != "HOADON" || n < 0 || n > MAX_DOI_TUONG)
    {
        loi = "Khoi HOADON khong hop le.";
        return false;
    }
    for (int i = 0; i < n; ++i)
    {
        HoaDon x;
        int soDong;
        if (!(in >> std::quoted(x.ma) >> std::quoted(x.ngay) >> x.tongTien >>
              soDong) ||
            soDong < 1 || soDong > MAX_DOI_TUONG || timHoaDon(ds, x.ma))
        {
            loi = "Tieu de hoa don sai hoac trung ma.";
            return false;
        }
        NodeChiTiet* cuoi = nullptr;
        for (int j = 0; j < soDong; ++j)
        {
            ChiTietHoaDon ct;
            if (!(in >> std::quoted(ct.maSP) >> std::quoted(ct.tenSP) >>
                  ct.donGia >> ct.soLuong))
            {
                loi = "Thieu hoac sai chi tiet hoa don.";
                giaiPhongChiTiet(x);
                return false;
            }
            NodeChiTiet* node = new NodeChiTiet{ct, nullptr};
            if (cuoi)
            {
                cuoi->next = node;
            }
            else
            {
                x.chiTiet = node;
            }
            cuoi = node;
        }
        if (!hoaDonHopLe(x, sp, loi))
        {
            giaiPhongChiTiet(x);
            return false;
        }
        // Kho trong file la kho sau ban; chi noi node, khong goi themHoaDon.
        NodeHoaDon* node = new NodeHoaDon{x, nullptr};
        if (!ds.head)
        {
            ds.head = node;
        }
        else
        {
            NodeHoaDon* p = ds.head;
            while (p->next)
            {
                p = p->next;
            }
            p->next = node;
        }
    }
    return true;
}

void ghiHoaDon(std::ostream& out, const DanhSachHoaDon& ds)
{
    out << "HOADON " << demHoaDon(ds) << '\n';
    for (NodeHoaDon* p = ds.head; p; p = p->next)
    {
        int n = 0;
        for (NodeChiTiet* q = p->data.chiTiet; q; q = q->next)
        {
            ++n;
        }
        out << std::quoted(p->data.ma) << ' ' << std::quoted(p->data.ngay)
            << ' ' << p->data.tongTien << ' ' << n << '\n';
        for (NodeChiTiet* q = p->data.chiTiet; q; q = q->next)
        {
            out << std::quoted(q->data.maSP) << ' '
                << std::quoted(q->data.tenSP) << ' ' << q->data.donGia << ' '
                << q->data.soLuong << '\n';
        }
    }
}
