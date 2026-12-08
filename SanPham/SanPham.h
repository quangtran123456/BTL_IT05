#pragma once
#include <iostream>
#include <string>

struct SanPham
{
    std::string ma;
    std::string ten;
    std::string loai;
    std::string donVi;
    long long donGia = 0;
    int tonKho = 0;
};

// Danh sach lien ket don luu san pham.
struct NodeSanPham
{
    SanPham data;
    NodeSanPham* next = nullptr;
};

struct DanhSachSanPham
{
    NodeSanPham* head = nullptr;
};

struct DanhSachHoaDon;

NodeSanPham* timSanPham(const DanhSachSanPham& ds, const std::string& ma);
int demSanPham(const DanhSachSanPham& ds);
bool sanPhamHopLe(const SanPham& sp);
bool themSanPham(DanhSachSanPham& ds, const SanPham& sp, std::string& loi);
bool suaSanPham(DanhSachSanPham& ds, const DanhSachHoaDon& hd,
                const std::string& maCu, const SanPham& moi, std::string& loi);
bool xoaSanPham(DanhSachSanPham& ds, const DanhSachHoaDon& hd,
                const std::string& ma, std::string& loi);
// Tim kiem: kieuTim 0 = dung ma, 1 = ten chua tu khoa (khong phan biet hoa
// thuong).
bool sanPhamKhop(const SanPham& sp, int kieuTim, const std::string& tuKhoa);
// Sap xep: tieuChi 1 = ma, 2 = ten, 3 = don gia, 4 = ton kho.
void sapXepSanPham(DanhSachSanPham& ds, int tieuChi, bool tang);
void inSanPham(const SanPham& sp, std::ostream& out);
void giaiPhongSanPham(DanhSachSanPham& ds);
bool docSanPham(std::istream& in, DanhSachSanPham& ds, std::string& loi);
void ghiSanPham(std::ostream& out, const DanhSachSanPham& ds);
