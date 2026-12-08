#pragma once
#include "HoaDon.h"

// Tinh tong, trung binh, dem (dem dung demSanPham va demHoaDon).
long long tongDoanhThu(const DanhSachHoaDon& ds);
long long tongTonKho(const DanhSachSanPham& ds);
double trungBinhHoaDon(const DanhSachHoaDon& ds);

// Tim lon nhat, nho nhat: in tat ca phan tu dat gia tri do, tra ve so luong.
int sanPhamGiaCucTri(const DanhSachSanPham& ds, bool lonNhat,
                     std::ostream& out);
int hoaDonCucTri(const DanhSachHoaDon& ds, bool lonNhat, std::ostream& out);

// Thong ke theo dieu kien: in cac phan tu thoa man, tra ve so luong.
int tonDuoiNguong(const DanhSachSanPham& ds, int nguong, std::ostream& out);
int sanPhamTheoLoai(const DanhSachSanPham& ds, const std::string& loai,
                    std::ostream& out);
int giaTrongKhoang(const DanhSachSanPham& ds, long long tu, long long den,
                   std::ostream& out);
int hoaDonTrenNguong(const DanhSachHoaDon& ds, long long nguong,
                     std::ostream& out);
long long doanhThuTheoNgay(const DanhSachHoaDon& ds, const std::string& tu,
                           const std::string& den);
