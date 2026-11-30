#pragma once
#include "SanPham.h"

struct ChiTietHoaDon
{
    std::string maSP;
    std::string tenSP;
    long long donGia = 0; // Chup lai gia luc ban, khong phu thuoc gia hien tai
    int soLuong = 0;
};

struct NodeChiTiet
{
    ChiTietHoaDon data;
    NodeChiTiet* next = nullptr;
};

struct HoaDon
{
    std::string ma;
    std::string ngay;
    NodeChiTiet* chiTiet = nullptr;
    long long tongTien = 0;
};

struct NodeHoaDon
{
    HoaDon data;
    NodeHoaDon* next = nullptr;
};

struct DanhSachHoaDon
{
    NodeHoaDon* head = nullptr;
};

NodeHoaDon* timHoaDon(const DanhSachHoaDon& ds, const std::string& ma);
NodeChiTiet* timChiTiet(const HoaDon& hd, const std::string& maSP);
int demHoaDon(const DanhSachHoaDon& ds);
bool daDuocBan(const DanhSachHoaDon& ds, const std::string& maSP);
// Them vao ban nhap, chua tru kho. Khi sua, truyen hoa don cu de giu gia cu.
bool themDong(HoaDon& nhap, const DanhSachSanPham& sp, const std::string& maSP,
              int soLuong, std::string& loi, const HoaDon* cu = nullptr);
// Thanh cong: chuyen quyen so huu chiTiet vao danh sach, nhap.chiTiet =
// nullptr. That bai: danh sach va kho khong doi; nguoi goi giai phong ban nhap.
bool themHoaDon(DanhSachHoaDon& ds, DanhSachSanPham& sp, HoaDon& nhap,
                std::string& loi);
bool suaHoaDon(DanhSachHoaDon& ds, DanhSachSanPham& sp, const std::string& maCu,
               HoaDon& nhap, std::string& loi);
bool xoaHoaDon(DanhSachHoaDon& ds, DanhSachSanPham& sp, const std::string& ma,
               std::string& loi);
bool hoaDonHopLe(const HoaDon& hd, const DanhSachSanPham& sp, std::string& loi);
void inHoaDon(const HoaDon& hd, std::ostream& out = std::cout);
void inDanhSachHoaDon(const DanhSachHoaDon& ds);
int timTheoNgay(const DanhSachHoaDon& ds, const std::string& ngay);
void giaiPhongChiTiet(HoaDon& hd);
void giaiPhongHoaDon(DanhSachHoaDon& ds); // Khong hoan kho khi don dep bo nho
// Nap hoa don da ban, KHONG tru kho. LuuTru goi ham nay voi danh sach tam.
bool docHoaDon(std::istream& in, DanhSachHoaDon& ds, const DanhSachSanPham& sp,
               std::string& loi);
void ghiHoaDon(std::ostream& out, const DanhSachHoaDon& ds);
void menuHoaDon(DanhSachHoaDon& ds, DanhSachSanPham& sp);
