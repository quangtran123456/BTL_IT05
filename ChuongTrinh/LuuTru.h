#pragma once
#include "HoaDon.h"
#include <filesystem>

// Mot file chua ca san pham va hoa don.
bool docDuLieu(const std::filesystem::path& file, DanhSachSanPham& sp,
               DanhSachHoaDon& hd, std::string& loi);
bool luuDuLieu(const std::filesystem::path& file, const DanhSachSanPham& sp,
               const DanhSachHoaDon& hd, std::string& loi);
