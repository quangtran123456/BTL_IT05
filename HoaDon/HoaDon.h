#pragma once
#include "SanPham.h"

// Mot dong hang trong hoa don. Luu lai ten va gia luc ban.
struct ChiTietHoaDon
{
    std::string maSP;
    std::string tenSP;
    long long donGia = 0;
    int soLuong = 0;
};

// Danh sach lien ket don cac dong hang cua mot hoa don.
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

// Danh sach lien ket don luu hoa don.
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

// Cac ham lam viec voi danh sach dong hang cua mot hoa don.
void themChiTiet(HoaDon& hd, const ChiTietHoaDon& ct);
bool themDong(HoaDon& hd, const DanhSachSanPham& sp, const std::string& maSP,
              int soLuong, std::string& loi);
bool xoaDong(HoaDon& hd, const std::string& maSP);
void giaiPhongChiTiet(HoaDon& hd);

// Them, sua, xoa hoa don va cap nhat ton kho. Thanh cong thi danh sach giu
// cac dong hang cua "moi", con moi.chiTiet duoc dat ve nullptr.
bool themHoaDon(DanhSachHoaDon& ds, DanhSachSanPham& sp, HoaDon& moi,
                std::string& loi);
bool suaHoaDon(DanhSachHoaDon& ds, DanhSachSanPham& sp, const std::string& maCu,
               HoaDon& moi, std::string& loi);
bool xoaHoaDon(DanhSachHoaDon& ds, DanhSachSanPham& sp, const std::string& ma,
               std::string& loi);

// Tim kiem: kieuTim 0 = dung ma, 1 = dung ngay.
bool hoaDonKhop(const HoaDon& hd, int kieuTim, const std::string& tuKhoa);
void inHoaDon(const HoaDon& hd, std::ostream& out);
void giaiPhongHoaDon(DanhSachHoaDon& ds);
// Ton kho trong file la ton sau khi ban, nen doc hoa don KHONG tru kho.
bool docHoaDon(std::istream& in, DanhSachHoaDon& ds, const DanhSachSanPham& sp,
               std::string& loi);
void ghiHoaDon(std::ostream& out, const DanhSachHoaDon& ds);
