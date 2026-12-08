#include "ThongKe.h"
#include "TienIch.h"

long long tongDoanhThu(const DanhSachHoaDon& ds)
{
    long long tong = 0;
    for (NodeHoaDon* p = ds.head; p != nullptr; p = p->next)
    {
        tong += p->data.tongTien;
    }
    return tong;
}

long long tongTonKho(const DanhSachSanPham& ds)
{
    long long tong = 0;
    for (NodeSanPham* p = ds.head; p != nullptr; p = p->next)
    {
        tong += p->data.tonKho;
    }
    return tong;
}

double trungBinhHoaDon(const DanhSachHoaDon& ds)
{
    int n = demHoaDon(ds);
    if (n == 0)
    {
        return 0;
    }
    return (double)tongDoanhThu(ds) / n;
}

// Luot 1: tim gia lon nhat (nho nhat). Luot 2: in moi san pham co gia do.
int sanPhamGiaCucTri(const DanhSachSanPham& ds, bool lonNhat, std::ostream& out)
{
    if (ds.head == nullptr)
    {
        return 0;
    }
    long long gia = ds.head->data.donGia;
    for (NodeSanPham* p = ds.head->next; p != nullptr; p = p->next)
    {
        if ((lonNhat && p->data.donGia > gia) ||
            (!lonNhat && p->data.donGia < gia))
        {
            gia = p->data.donGia;
        }
    }
    int n = 0;
    for (NodeSanPham* p = ds.head; p != nullptr; p = p->next)
    {
        if (p->data.donGia == gia)
        {
            inSanPham(p->data, out);
            ++n;
        }
    }
    return n;
}

int hoaDonCucTri(const DanhSachHoaDon& ds, bool lonNhat, std::ostream& out)
{
    if (ds.head == nullptr)
    {
        return 0;
    }
    long long tien = ds.head->data.tongTien;
    for (NodeHoaDon* p = ds.head->next; p != nullptr; p = p->next)
    {
        if ((lonNhat && p->data.tongTien > tien) ||
            (!lonNhat && p->data.tongTien < tien))
        {
            tien = p->data.tongTien;
        }
    }
    int n = 0;
    for (NodeHoaDon* p = ds.head; p != nullptr; p = p->next)
    {
        if (p->data.tongTien == tien)
        {
            inHoaDon(p->data, out);
            ++n;
        }
    }
    return n;
}

int tonDuoiNguong(const DanhSachSanPham& ds, int nguong, std::ostream& out)
{
    int n = 0;
    for (NodeSanPham* p = ds.head; p != nullptr; p = p->next)
    {
        if (p->data.tonKho < nguong)
        {
            inSanPham(p->data, out);
            ++n;
        }
    }
    return n;
}

int sanPhamTheoLoai(const DanhSachSanPham& ds, const std::string& loai,
                    std::ostream& out)
{
    int n = 0;
    for (NodeSanPham* p = ds.head; p != nullptr; p = p->next)
    {
        if (chuThuong(p->data.loai) == chuThuong(loai))
        {
            inSanPham(p->data, out);
            ++n;
        }
    }
    return n;
}

int giaTrongKhoang(const DanhSachSanPham& ds, long long tu, long long den,
                   std::ostream& out)
{
    int n = 0;
    for (NodeSanPham* p = ds.head; p != nullptr; p = p->next)
    {
        if (p->data.donGia >= tu && p->data.donGia <= den)
        {
            inSanPham(p->data, out);
            ++n;
        }
    }
    return n;
}

int hoaDonTrenNguong(const DanhSachHoaDon& ds, long long nguong,
                     std::ostream& out)
{
    int n = 0;
    for (NodeHoaDon* p = ds.head; p != nullptr; p = p->next)
    {
        if (p->data.tongTien > nguong)
        {
            inHoaDon(p->data, out);
            ++n;
        }
    }
    return n;
}

// Hai ngay da duoc kiem tra hop le truoc khi goi.
long long doanhThuTheoNgay(const DanhSachHoaDon& ds, const std::string& tu,
                           const std::string& den)
{
    int ngayTu = khoaNgay(tu);
    int ngayDen = khoaNgay(den);
    long long tong = 0;
    for (NodeHoaDon* p = ds.head; p != nullptr; p = p->next)
    {
        int ngay = khoaNgay(p->data.ngay);
        if (ngay >= ngayTu && ngay <= ngayDen)
        {
            tong += p->data.tongTien;
        }
    }
    return tong;
}
