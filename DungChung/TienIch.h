#pragma once
#include <string>

// Gioi han khi nhap so tu ban phim.
const int MAX_SO_LUONG = 1000000;
const long long MAX_DON_GIA = 1000000000LL;

bool maHopLe(const std::string& ma);     // khong rong, khong co dau cach
bool chuoiHopLe(const std::string& s);   // khong rong
bool ngayHopLe(const std::string& ngay); // dang dd/mm/yyyy
int khoaNgay(const std::string& ngay);   // doi thanh so yyyymmdd de so sanh
std::string chuThuong(std::string s);    // doi chu hoa thanh chu thuong
