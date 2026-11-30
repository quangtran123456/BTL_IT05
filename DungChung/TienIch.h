#pragma once
#include <string>

// Gioi han nho, phu hop bai tap va tranh tran so khi tinh tien.
const int MAX_SO_LUONG = 1000000;
const int MAX_DOI_TUONG = 1000;
const long long MAX_DON_GIA = 1000000000LL;
const long long MAX_TONG_HD = 1000000000000000LL;

bool maHopLe(const std::string& ma);
bool chuoiHopLe(const std::string& s, int gioiHan = 80);
bool ngayHopLe(const std::string& ngay); // dd/mm/yyyy, nam 1900..9999
int khoaNgay(const std::string& ngay);   // yyyymmdd, chi goi sau khi kiem tra
std::string
chuThuong(std::string s); // Doi chu ASCII; giu nguyen dau tieng Viet
std::string nhapChuoi(const std::string& nhac);
long long nhapSo(const std::string& nhac, long long nho, long long lon);
