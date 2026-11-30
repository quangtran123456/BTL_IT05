#pragma once
#define NOMINMAX
#ifndef UNICODE
#define UNICODE
#endif
#ifndef _UNICODE
#define _UNICODE
#endif
#include <windows.h>
#include <commctrl.h>
#include "LuuTru.h"
#include "ThongKe.h"
#include "TienIch.h"

// Du lieu chung cua mot lan chay. Cac trang chi goi ham nghiep vu de sua.
extern DanhSachSanPham dsSanPham;
extern DanhSachHoaDon dsHoaDon;
extern HWND cuaSoChinh;
extern HFONT phongChu;
extern bool daThayDoi;
#ifdef KIEM_THU_GIAO_DIEN
extern std::string loiGiaoDien;
int kiemThuCuaSo(HWND sanPham, HWND hoaDon, HWND thongKe);
#endif

HWND taoDieuKhien(HWND cha, const wchar_t* lop, const wchar_t* chu, int id,
                  int x, int y, int rong, int cao, DWORD kieu = 0);
HWND taoNhan(HWND cha, const wchar_t* chu, int x, int y, int rong);
HWND taoO(HWND cha, int id, int x, int y, int rong, int gioiHan);
HWND taoNut(HWND cha, const wchar_t* chu, int id, int x, int y, int rong);
HWND taoBang(HWND cha, int id, int x, int y, int rong, int cao);
void themCot(HWND bang, int cot, const wchar_t* ten, int rong);
void datO(HWND bang, int dong, int cot, const std::string& chu);
std::string docO(HWND o);
void dienO(HWND o, const std::string& chu);
std::wstring sangRong(const std::string& chu);
std::string sangUTF8(const std::wstring& chu);
bool docSo(HWND o, long long nho, long long lon, long long& so);
int luaChon(HWND hop);
void themLuaChon(HWND hop, const wchar_t* chu);
std::string maDongChon(HWND bang);
void baoLoi(const std::string& loi);
bool hoi(const wchar_t* chu);
void baoDaSua(const wchar_t* chu);

// Moi trang nam trong thu muc nghiep vu cua nguoi phu trach.
void taoTrangSanPham(HWND trang);
void napBangSanPham();
void chonSanPham();
void xuLySanPham(int id);
void taoTrangHoaDon(HWND trang);
void napBangHoaDon();
void napChonSanPham();
void chonHoaDon();
void chonDongHoaDon();
void xuLyHoaDon(int id);
void boNhapHoaDon();
bool coNhapHoaDon();
void taoTrangThongKe(HWND trang);
void xuLyThongKe(int id);
