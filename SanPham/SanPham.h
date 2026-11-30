#pragma once
#include <string>
#include <iosfwd>
#include <iostream>

struct SanPham
{
    std::string ma;
    std::string ten;
    std::string loai;
    std::string donVi;
    long long donGia = 0;
    int tonKho = 0;
};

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
// out cho phep in ra console hoac lay chuoi de hien tren cua so.
void inSanPham(const SanPham& sp, std::ostream& out = std::cout);
void inDanhSachSanPham(const DanhSachSanPham& ds);
int timTheoTen(const DanhSachSanPham& ds, const std::string& tuKhoa);
// 1: ma, 2: ten, 3: don gia, 4: ton kho. Doi du lieu, khong doi lien ket.
void sapXepSanPham(DanhSachSanPham& ds, int tieuChi, bool tang = true);
void giaiPhongSanPham(DanhSachSanPham& ds);
// Doc vao danh sach tam do LuuTru tao. Loi thi ben goi don danh sach tam.
bool docSanPham(std::istream& in, DanhSachSanPham& ds, std::string& loi);
void ghiSanPham(std::ostream& out, const DanhSachSanPham& ds);
void menuSanPham(DanhSachSanPham& ds, const DanhSachHoaDon& hd);
