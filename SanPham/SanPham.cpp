#include "SanPham.h"
#include "HoaDon.h"
#include "TienIch.h"
#include <iomanip>
#include <utility>

NodeSanPham* timSanPham(const DanhSachSanPham& ds, const std::string& ma)
{
    for (NodeSanPham* p = ds.head; p != nullptr; p = p->next)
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
    for (NodeSanPham* p = ds.head; p != nullptr; p = p->next)
    {
        ++n;
    }
    return n;
}

bool sanPhamHopLe(const SanPham& sp)
{
    return maHopLe(sp.ma) && chuoiHopLe(sp.ten) && chuoiHopLe(sp.loai) &&
           chuoiHopLe(sp.donVi) && sp.donGia > 0 && sp.tonKho >= 0;
}

// Them node moi vao cuoi danh sach.
bool themSanPham(DanhSachSanPham& ds, const SanPham& sp, std::string& loi)
{
    if (!sanPhamHopLe(sp))
    {
        loi = "Thong tin san pham khong hop le.";
        return false;
    }
    if (timSanPham(ds, sp.ma) != nullptr)
    {
        loi = "Trung ma san pham.";
        return false;
    }
    NodeSanPham* node = new NodeSanPham{sp, nullptr};
    if (ds.head == nullptr)
    {
        ds.head = node;
        return true;
    }
    NodeSanPham* p = ds.head;
    while (p->next != nullptr)
    {
        p = p->next;
    }
    p->next = node;
    return true;
}

bool suaSanPham(DanhSachSanPham& ds, const DanhSachHoaDon& hd,
                const std::string& maCu, const SanPham& moi, std::string& loi)
{
    NodeSanPham* p = timSanPham(ds, maCu);
    if (p == nullptr)
    {
        loi = "Khong tim thay san pham.";
        return false;
    }
    if (!sanPhamHopLe(moi))
    {
        loi = "Thong tin san pham khong hop le.";
        return false;
    }
    if (moi.ma != maCu)
    {
        if (daDuocBan(hd, maCu))
        {
            loi = "Khong doi ma san pham da co trong hoa don.";
            return false;
        }
        if (timSanPham(ds, moi.ma) != nullptr)
        {
            loi = "Trung ma san pham.";
            return false;
        }
    }
    p->data = moi;
    return true;
}

// Xoa node: tim node can xoa va node dung truoc no, roi noi lai lien ket.
bool xoaSanPham(DanhSachSanPham& ds, const DanhSachHoaDon& hd,
                const std::string& ma, std::string& loi)
{
    if (daDuocBan(hd, ma))
    {
        loi = "Khong xoa san pham da co trong hoa don.";
        return false;
    }
    NodeSanPham* truoc = nullptr;
    NodeSanPham* p = ds.head;
    while (p != nullptr && p->data.ma != ma)
    {
        truoc = p;
        p = p->next;
    }
    if (p == nullptr)
    {
        loi = "Khong tim thay san pham.";
        return false;
    }
    if (truoc == nullptr)
    {
        ds.head = p->next; // xoa node dau
    }
    else
    {
        truoc->next = p->next;
    }
    delete p;
    return true;
}

bool sanPhamKhop(const SanPham& sp, int kieuTim, const std::string& tuKhoa)
{
    if (kieuTim == 0)
    {
        return sp.ma == tuKhoa;
    }
    return chuThuong(sp.ten).find(chuThuong(tuKhoa)) != std::string::npos;
}

// So sanh hai san pham theo tieu chi: tra ve so am neu a dung truoc b.
static int soSanh(const SanPham& a, const SanPham& b, int tieuChi)
{
    if (tieuChi == 2)
    {
        return chuThuong(a.ten).compare(chuThuong(b.ten));
    }
    if (tieuChi == 3 && a.donGia != b.donGia)
    {
        return a.donGia < b.donGia ? -1 : 1;
    }
    if (tieuChi == 4 && a.tonKho != b.tonKho)
    {
        return a.tonKho < b.tonKho ? -1 : 1;
    }
    return a.ma.compare(b.ma); // tieu chi 1, hoac bang nhau thi xep theo ma
}

// Selection sort: moi luot tim phan tu nho nhat (hoac lon nhat) trong doan
// chua xep roi doi du lieu voi node p. Chi doi du lieu, khong doi lien ket.
void sapXepSanPham(DanhSachSanPham& ds, int tieuChi, bool tang)
{
    for (NodeSanPham* p = ds.head; p != nullptr; p = p->next)
    {
        NodeSanPham* chon = p;
        for (NodeSanPham* q = p->next; q != nullptr; q = q->next)
        {
            int kq = soSanh(q->data, chon->data, tieuChi);
            if ((tang && kq < 0) || (!tang && kq > 0))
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

void inSanPham(const SanPham& sp, std::ostream& out)
{
    out << sp.ma << " | " << sp.ten << " | " << sp.loai << " | " << sp.donVi
        << " | Gia: " << sp.donGia << " | Ton: " << sp.tonKho << '\n';
}

void giaiPhongSanPham(DanhSachSanPham& ds)
{
    while (ds.head != nullptr)
    {
        NodeSanPham* p = ds.head;
        ds.head = p->next;
        delete p;
    }
}

// Dinh dang: SANPHAM n, sau do n dong "ma" "ten" "loai" "donVi" gia ton.
bool docSanPham(std::istream& in, DanhSachSanPham& ds, std::string& loi)
{
    std::string nhan;
    int n;
    if (!(in >> nhan >> n) || nhan != "SANPHAM" || n < 0)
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
    for (NodeSanPham* p = ds.head; p != nullptr; p = p->next)
    {
        const SanPham& x = p->data;
        out << std::quoted(x.ma) << ' ' << std::quoted(x.ten) << ' '
            << std::quoted(x.loai) << ' ' << std::quoted(x.donVi) << ' '
            << x.donGia << ' ' << x.tonKho << '\n';
    }
}
