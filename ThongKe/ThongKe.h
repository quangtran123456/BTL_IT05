#pragma once
#include "HoaDon.h"

long long tongDoanhThu(const DanhSachHoaDon& ds);
long long tongTonKho(const DanhSachSanPham& ds);
double trungBinhHoaDon(const DanhSachHoaDon& ds);
int sanPhamGiaCucTri(const DanhSachSanPham& ds, bool lonNhat,
                     std::ostream& out = std::cout);
int hoaDonCucTri(const DanhSachHoaDon& ds, bool lonNhat,
                 std::ostream& out = std::cout);
int tonDuoiNguong(const DanhSachSanPham& ds, int nguong,
                  std::ostream& out = std::cout);
int hetHang(const DanhSachSanPham& ds, std::ostream& out = std::cout);
int giaTrongKhoang(const DanhSachSanPham& ds, long long tu, long long den,
                   std::ostream& out = std::cout);
int hoaDonTrenNguong(const DanhSachHoaDon& ds, long long nguong,
                     std::ostream& out = std::cout);
bool doanhThuTheoNgay(const DanhSachHoaDon& ds, const std::string& tu,
                      const std::string& den, long long& tong);
void inThongKeTongHop(const DanhSachSanPham& sp, const DanhSachHoaDon& hd,
                      std::ostream& out = std::cout);
void menuThongKe(const DanhSachSanPham& sp, const DanhSachHoaDon& hd);
