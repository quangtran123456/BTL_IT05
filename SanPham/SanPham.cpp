#include "SanPham.h"
#include "HoaDon.h"
#include "TienIch.h"
#include <iostream>
#include <utility>
#include <iomanip>

NodeSanPham* timSanPham(const DanhSachSanPham& ds, const std::string& ma)
{
    for (NodeSanPham* p = ds.head; p; p = p->next)
    {
        if (p->data.ma == ma)
        {
            return p;
        }
    }
    return nullptr;
}

int demSanPham(const DanhSachSanPham& ds)
{
    int n = 0;
    for (NodeSanPham* p = ds.head; p; p = p->next)
    {
        ++n;
    }
    return n;
}

bool sanPhamHopLe(const SanPham& sp)
{
    return maHopLe(sp.ma) && chuoiHopLe(sp.ten) && chuoiHopLe(sp.loai, 40) &&
           chuoiHopLe(sp.donVi, 20) && sp.donGia > 0 &&
           sp.donGia <= MAX_DON_GIA && sp.tonKho >= 0 &&
           sp.tonKho <= MAX_SO_LUONG;
}

bool themSanPham(DanhSachSanPham& ds, const SanPham& sp, std::string& loi)
{
    loi.clear();
    if (!sanPhamHopLe(sp))
    {
        loi = "Thong tin san pham khong hop le.";
        return false;
    }
    if (timSanPham(ds, sp.ma))
    {
        loi = "Trung ma san pham.";
        return false;
    }
    if (demSanPham(ds) >= MAX_DOI_TUONG)
    {
        loi = "Danh sach san pham da day.";
        return false;
    }
    NodeSanPham* node = new NodeSanPham{sp, nullptr};
    if (!ds.head)
    {
        ds.head = node;
    }
    else
    {
        NodeSanPham* p = ds.head;
        while (p->next)
        {
            p = p->next;
        }
        p->next = node;
    }
    return true;
}

bool suaSanPham(DanhSachSanPham& ds, const DanhSachHoaDon& hd,
                const std::string& maCu, const SanPham& moi, std::string& loi)
{
    loi.clear();
    NodeSanPham* p = timSanPham(ds, maCu);
    if (!p)
    {
        loi = "Khong tim thay san pham.";
        return false;
    }
    if (!sanPhamHopLe(moi))
    {
        loi = "Thong tin san pham khong hop le.";
        return false;
    }
    if (moi.ma != maCu && daDuocBan(hd, maCu))
    {
        loi = "Khong doi ma san pham da co trong hoa don.";
        return false;
    }
    if (moi.ma != maCu && timSanPham(ds, moi.ma))
    {
        loi = "Trung ma san pham.";
        return false;
    }
    p->data = moi;
    return true;
}

bool xoaSanPham(DanhSachSanPham& ds, const DanhSachHoaDon& hd,
                const std::string& ma, std::string& loi)
{
    loi.clear();
    if (daDuocBan(hd, ma))
    {
        loi = "Khong xoa san pham da co trong hoa don.";
        return false;
    }
    NodeSanPham* p = ds.head;
    NodeSanPham* truoc = nullptr;
    while (p && p->data.ma != ma)
    {
        truoc = p;
        p = p->next;
    }
    if (!p)
    {
        loi = "Khong tim thay san pham.";
        return false;
    }
    if (truoc)
    {
        truoc->next = p->next;
    }
    else
    {
        ds.head = p->next;
    }
    delete p;
    return true;
}

void inSanPham(const SanPham& sp)
{
    std::cout << sp.ma << " | " << sp.ten << " | " << sp.loai << " | "
              << sp.donVi << " | Gia: " << sp.donGia << " | Ton: " << sp.tonKho
              << '\n';
}

void inDanhSachSanPham(const DanhSachSanPham& ds)
{
    if (!ds.head)
    {
        std::cout << "Danh sach san pham rong.\n";
    }
    for (NodeSanPham* p = ds.head; p; p = p->next)
    {
        inSanPham(p->data);
    }
}

int timTheoTen(const DanhSachSanPham& ds, const std::string& tuKhoa)
{
    int n = 0;
    if (!chuoiHopLe(tuKhoa))
    {
        return 0;
    }
    std::string tenCanTim = chuThuong(tuKhoa);
    for (NodeSanPham* p = ds.head; p; p = p->next)
    {
        if (chuThuong(p->data.ten).find(tenCanTim) != std::string::npos)
        {
            inSanPham(p->data);
            ++n;
        }
    }
    return n;
}

// Selection sort: moi luot chon phan tu dung thu tu de dua len dau doan chua
// xep.
void sapXepSanPham(DanhSachSanPham& ds, int tieuChi, bool tang)
{
    if (tieuChi < 1 || tieuChi > 4)
    {
        return;
    }
    for (NodeSanPham* p = ds.head; p; p = p->next)
    {
        NodeSanPham* chon = p;
        for (NodeSanPham* q = p->next; q; q = q->next)
        {
            // soSanh am: q nho hon; bang 0: bang nhau; duong: q lon hon.
            int soSanh = 0;
            if (tieuChi == 1)
            {
                soSanh = q->data.ma.compare(chon->data.ma);
            }
            if (tieuChi == 2)
            {
                soSanh =
                    chuThuong(q->data.ten).compare(chuThuong(chon->data.ten));
            }
            if (tieuChi == 3)
            {
                if (q->data.donGia < chon->data.donGia)
                {
                    soSanh = -1;
                }
                else if (q->data.donGia > chon->data.donGia)
                {
                    soSanh = 1;
                }
            }
            if (tieuChi == 4)
            {
                if (q->data.tonKho < chon->data.tonKho)
                {
                    soSanh = -1;
                }
                else if (q->data.tonKho > chon->data.tonKho)
                {
                    soSanh = 1;
                }
            }
            if (soSanh == 0)
            {
                soSanh = q->data.ma.compare(chon->data.ma);
            }
            if ((tang && soSanh < 0) || (!tang && soSanh > 0))
            {
                chon = q;
            }
        }
        if (chon != p)
        {
            std::swap(chon->data, p->data);
        }
    }
}

void giaiPhongSanPham(DanhSachSanPham& ds)
{
    while (ds.head)
    {
        NodeSanPham* p = ds.head;
        ds.head = p->next;
        delete p;
    }
}

static SanPham nhapSanPham()
{
    SanPham sp;
    sp.ma = nhapChuoi("Ma (A-Z, 0-9, _ hoac -, toi da 20): ");
    sp.ten = nhapChuoi("Ten (toi da 80 byte): ");
    sp.loai = nhapChuoi("Loai (toi da 40 byte): ");
    sp.donVi = nhapChuoi("Don vi (toi da 20 byte): ");
    sp.donGia = nhapSo("Don gia VND: ", 1, MAX_DON_GIA);
    sp.tonKho = static_cast<int>(nhapSo("So luong ton: ", 0, MAX_SO_LUONG));
    return sp;
}

void menuSanPham(DanhSachSanPham& ds, const DanhSachHoaDon& hd)
{
    while (true)
    {
        std::cout << "\nSAN PHAM\n";
        std::cout << "1. Nhap nhieu san pham\n";
        std::cout << "2. In danh sach\n";
        std::cout << "3. Them\n";
        std::cout << "4. Sua\n";
        std::cout << "5. Xoa\n";
        std::cout << "6. Tim ma\n";
        std::cout << "7. Tim ten\n";
        std::cout << "8. Sap xep\n";
        std::cout << "0. Quay lai\n";
        int c = static_cast<int>(nhapSo("Chon: ", 0, 8));
        if (!c)
        {
            return;
        }
        std::string loi;
        if (c == 1 || c == 3)
        {
            int n = c == 1 ? static_cast<int>(nhapSo(
                                 "So san pham nhap them: ", 1, MAX_DOI_TUONG))
                           : 1;
            for (int i = 0; i < n; ++i)
            {
                SanPham sp = nhapSanPham();
                std::cout << (themSanPham(ds, sp, loi) ? "Da them." : loi)
                          << '\n';
            }
        }
        if (c == 2)
        {
            inDanhSachSanPham(ds);
        }
        if (c == 4)
        {
            std::string ma = nhapChuoi("Ma can sua: ");
            if (!timSanPham(ds, ma))
            {
                std::cout << "Khong tim thay.\n";
                continue;
            }
            SanPham sp = nhapSanPham();
            std::cout << (suaSanPham(ds, hd, ma, sp, loi) ? "Da sua." : loi)
                      << '\n';
        }
        if (c == 5)
        {
            std::string ma = nhapChuoi("Ma can xoa: ");
            std::cout << (xoaSanPham(ds, hd, ma, loi) ? "Da xoa." : loi)
                      << '\n';
        }
        if (c == 6)
        {
            NodeSanPham* p = timSanPham(ds, nhapChuoi("Ma can tim: "));
            if (p)
            {
                inSanPham(p->data);
            }
            else
            {
                std::cout << "Khong tim thay.\n";
            }
        }
        if (c == 7 && !timTheoTen(ds, nhapChuoi("Ten can tim: ")))
        {
            std::cout << "Khong tim thay.\n";
        }
        if (c == 8)
        {
            int k = static_cast<int>(nhapSo("1.Ma 2.Ten 3.Gia 4.Ton: ", 1, 4));
            bool tang = nhapSo("1.Tang 0.Giam: ", 0, 1) == 1;
            sapXepSanPham(ds, k, tang);
            inDanhSachSanPham(ds);
        }
    }
}

bool docSanPham(std::istream& in, DanhSachSanPham& ds, std::string& loi)
{
    std::string nhan;
    int n;
    if (!(in >> nhan >> n) || nhan != "SANPHAM" || n < 0 || n > MAX_DOI_TUONG)
    {
        loi = "Khoi SANPHAM khong hop le.";
        return false;
    }
    for (int i = 0; i < n; ++i)
    {
        SanPham x;
        if (!(in >> std::quoted(x.ma) >> std::quoted(x.ten) >>
              std::quoted(x.loai) >> std::quoted(x.donVi) >> x.donGia >>
              x.tonKho))
        {
            loi = "Thieu hoac sai du lieu san pham.";
            return false;
        }
        if (!themSanPham(ds, x, loi))
        {
            return false;
        }
    }
    return true;
}

void ghiSanPham(std::ostream& out, const DanhSachSanPham& ds)
{
    out << "SANPHAM " << demSanPham(ds) << '\n';
    for (NodeSanPham* p = ds.head; p; p = p->next)
    {
        const SanPham& x = p->data;
        out << std::quoted(x.ma) << ' ' << std::quoted(x.ten) << ' '
            << std::quoted(x.loai) << ' ' << std::quoted(x.donVi) << ' '
            << x.donGia << ' ' << x.tonKho << '\n';
    }
}
