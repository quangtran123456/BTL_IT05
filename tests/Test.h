#pragma once
#include "SanPham.h"
#include "HoaDon.h"
#include "ThongKe.h"
#include "LuuTru.h"
#include "TienIch.h"
#include <string>

void kiemTra(bool dung, const std::string& ma, const std::string& moTa);
void taoMau(DanhSachSanPham& sp, DanhSachHoaDon& hd);
std::string chupDuLieu(const DanhSachSanPham& sp, const DanhSachHoaDon& hd);
void testSanPham();
void testHoaDon();
void testThongKe();
void testLuuTru();
