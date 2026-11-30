#include "ThongKe.h"
#include "TienIch.h"
#include <iostream>
#include <iomanip>

long long tongDoanhThu(const DanhSachHoaDon& ds)
{
    long long tong = 0;
    for (NodeHoaDon* p = ds.head; p; p = p->next)
    {
        tong += p->data.tongTien;
    }
    return tong;
}

long long tongTonKho(const DanhSachSanPham& ds)
{
    long long tong = 0;
    for (NodeSanPham* p = ds.head; p; p = p->next)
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
    return static_cast<double>(tongDoanhThu(ds)) / n;
}

// Hai luot duyet: tim gia tri cuc tri, sau do in TAT CA phan tu dong hang.
int sanPhamGiaCucTri(const DanhSachSanPham& ds, bool lonNhat, std::ostream& out)
{
    if (!ds.head)
    {
        out << "Danh sach san pham rong.\n";
        return 0;
    }
    long long gia = ds.head->data.donGia;
    for (NodeSanPham* p = ds.head->next; p; p = p->next)
    {
        if ((lonNhat && p->data.donGia > gia) ||
            (!lonNhat && p->data.donGia < gia))
        {
            gia = p->data.donGia;
        }
    }
    int n = 0;
    for (NodeSanPham* p = ds.head; p; p = p->next)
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
    if (!ds.head)
    {
        out << "Danh sach hoa don rong.\n";
        return 0;
    }
    long long tien = ds.head->data.tongTien;
    for (NodeHoaDon* p = ds.head->next; p; p = p->next)
    {
        if ((lonNhat && p->data.tongTien > tien) ||
            (!lonNhat && p->data.tongTien < tien))
        {
            tien = p->data.tongTien;
        }
    }
    int n = 0;
    for (NodeHoaDon* p = ds.head; p; p = p->next)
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
    for (NodeSanPham* p = ds.head; p; p = p->next)
    {
        if (p->data.tonKho < nguong)
        {
            inSanPham(p->data, out);
            ++n;
        }
    }
    return n;
}

int hetHang(const DanhSachSanPham& ds, std::ostream& out)
{
    // Ton kho la so nguyen khong am, nen ton < 1 cung chinh la ton = 0.
    return tonDuoiNguong(ds, 1, out);
}

int giaTrongKhoang(const DanhSachSanPham& ds, long long tu, long long den,
                   std::ostream& out)
{
    if (tu < 0 || tu > den)
    {
        return -1;
    }
    int n = 0;
    for (NodeSanPham* p = ds.head; p; p = p->next)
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
    for (NodeHoaDon* p = ds.head; p; p = p->next)
    {
        if (p->data.tongTien > nguong)
        {
            inHoaDon(p->data, out);
            ++n;
        }
    }
    return n;
}

bool doanhThuTheoNgay(const DanhSachHoaDon& ds, const std::string& tu,
                      const std::string& den, long long& tong)
{
    tong = 0;
    if (!ngayHopLe(tu) || !ngayHopLe(den))
    {
        return false;
    }
    int ngayTu = khoaNgay(tu);
    int ngayDen = khoaNgay(den);
    if (ngayTu > ngayDen)
    {
        return false;
    }
    for (NodeHoaDon* p = ds.head; p; p = p->next)
    {
        int ngay = khoaNgay(p->data.ngay);
        if (ngay >= ngayTu && ngay <= ngayDen)
        {
            tong += p->data.tongTien;
        }
    }
    return true;
}

void inThongKeTongHop(const DanhSachSanPham& sp, const DanhSachHoaDon& hd,
                      std::ostream& out)
{
    out << "Tong doanh thu: " << tongDoanhThu(hd) << " VND\n"
        << "Tong ton kho: " << tongTonKho(sp) << '\n'
        << "Trung binh hoa don: " << std::fixed << std::setprecision(2)
        << trungBinhHoaDon(hd) << " VND\n"
        << "So ma san pham: " << demSanPham(sp) << '\n'
        << "So hoa don: " << demHoaDon(hd) << '\n';
}

void menuThongKe(const DanhSachSanPham& sp, const DanhSachHoaDon& hd)
{
    while (true)
    {
        std::cout << "\nTHONG KE\n";
        std::cout << "1. San pham gia cao nhat\n";
        std::cout << "2. San pham gia thap nhat\n";
        std::cout << "3. Hoa don lon nhat\n";
        std::cout << "4. Hoa don nho nhat\n";
        std::cout << "5. Tong, trung binh, dem (5 ket qua)\n";
        std::cout << "6. Ton duoi nguong\n";
        std::cout << "7. Het hang\n";
        std::cout << "8. Gia trong khoang\n";
        std::cout << "9. Hoa don tren nguong\n";
        std::cout << "10. Doanh thu theo khoang ngay\n";
        std::cout << "0. Quay lai\n";
        int luaChon = static_cast<int>(nhapSo("Chon: ", 0, 10));
        int soKetQua = 0;
        switch (luaChon)
        {
            case 0:
                return;
            case 1:
                sanPhamGiaCucTri(sp, true);
                break;
            case 2:
                sanPhamGiaCucTri(sp, false);
                break;
            case 3:
                hoaDonCucTri(hd, true);
                break;
            case 4:
                hoaDonCucTri(hd, false);
                break;
            case 5:
                inThongKeTongHop(sp, hd);
                break;
            case 6:
            {
                int nguong =
                    static_cast<int>(nhapSo("Nguong ton: ", 0, MAX_SO_LUONG));
                soKetQua = tonDuoiNguong(sp, nguong);
                std::cout << "So ket qua: " << soKetQua << '\n';
                break;
            }
            case 7:
                soKetQua = hetHang(sp);
                std::cout << "So ket qua: " << soKetQua << '\n';
                break;
            case 8:
            {
                long long tu = nhapSo("Gia tu: ", 0, MAX_DON_GIA);
                long long den = nhapSo("Gia den: ", 0, MAX_DON_GIA);
                if (tu > den)
                {
                    std::cout << "Khoang gia bi dao nguoc.\n";
                }
                else
                {
                    soKetQua = giaTrongKhoang(sp, tu, den);
                    std::cout << "So ket qua: " << soKetQua << '\n';
                }
                break;
            }
            case 9:
            {
                long long nguong = nhapSo("Nguong tien: ", 0, MAX_TONG_HD);
                soKetQua = hoaDonTrenNguong(hd, nguong);
                std::cout << "So ket qua: " << soKetQua << '\n';
                break;
            }
            case 10:
            {
                std::string tu = nhapChuoi("Tu ngay dd/mm/yyyy: ");
                std::string den = nhapChuoi("Den ngay dd/mm/yyyy: ");
                long long tong;
                if (doanhThuTheoNgay(hd, tu, den, tong))
                {
                    std::cout << "Doanh thu: " << tong << " VND\n";
                }
                else
                {
                    std::cout << "Khoang ngay khong hop le.\n";
                }
                break;
            }
        }
    }
}
