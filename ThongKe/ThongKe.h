#pragma once
#include "HoaDon.h"

long long tongDoanhThu(const DanhSachHoaDon& ds);
long long tongTonKho(const DanhSachSanPham& ds);
double trungBinhHoaDon(const DanhSachHoaDon& ds);
int sanPhamGiaCucTri(const DanhSachSanPham& ds, bool lonNhat);
int hoaDonCucTri(const DanhSachHoaDon& ds, bool lonNhat);
int tonDuoiNguong(const DanhSachSanPham& ds, int nguong);
int hetHang(const DanhSachSanPham& ds);
int giaTrongKhoang(const DanhSachSanPham& ds, long long tu, long long den);
int hoaDonTrenNguong(const DanhSachHoaDon& ds, long long nguong);
bool doanhThuTheoNgay(const DanhSachHoaDon& ds, const std::string& tu,
                      const std::string& den, long long& tong);
void inThongKeTongHop(const DanhSachSanPham& sp, const DanhSachHoaDon& hd);
void menuThongKe(const DanhSachSanPham& sp, const DanhSachHoaDon& hd);
