#include "TienIch.h"
#include <iostream>
#include <sstream>
#include <stdexcept>

bool maHopLe(const std::string& ma)
{
    if (ma.empty() || ma.size() > 20)
    {
        return false;
    }
    for (char c : ma)
    {
        if (!((c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9') || c == '_' ||
              c == '-'))
        {
            return false;
        }
    }
    return true;
}

bool chuoiHopLe(const std::string& s, int gioiHan)
{
    if (s.empty() || s.size() > static_cast<size_t>(gioiHan))
    {
        return false;
    }
    bool coChu = false;
    for (unsigned char c : s)
    {
        if (c < 32 || c == 127)
        {
            return false;
        }
        if (c != ' ')
        {
            coChu = true;
        }
    }
    return coChu;
}

bool ngayHopLe(const std::string& ngay)
{
    if (ngay.size() != 10 || ngay[2] != '/' || ngay[5] != '/')
    {
        return false;
    }
    for (int i = 0; i < 10; ++i)
    {
        if (i != 2 && i != 5 && (ngay[i] < '0' || ngay[i] > '9'))
        {
            return false;
        }
    }
    int d = std::stoi(ngay.substr(0, 2)), m = std::stoi(ngay.substr(3, 2));
    int y = std::stoi(ngay.substr(6, 4));
    if (y < 1900 || m < 1 || m > 12 || d < 1)
    {
        return false;
    }
    int soNgay[] = {0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (y % 400 == 0 || (y % 4 == 0 && y % 100 != 0))
    {
        soNgay[2] = 29;
    }
    return d <= soNgay[m];
}

int khoaNgay(const std::string& ngay)
{
    return std::stoi(ngay.substr(6, 4)) * 10000 +
           std::stoi(ngay.substr(3, 2)) * 100 + std::stoi(ngay.substr(0, 2));
}

std::string chuThuong(std::string s)
{
    for (char& c : s)
    {
        if (c >= 'A' && c <= 'Z')
        {
            c = c - 'A' + 'a';
        }
    }
    return s;
}

std::string nhapChuoi(const std::string& nhac)
{
    std::cout << nhac;
    std::string s;
    if (!std::getline(std::cin, s))
    {
        throw std::runtime_error("Ket thuc nhap (EOF).");
    }
    size_t dau = s.find_first_not_of(" \t\r");
    if (dau == std::string::npos)
    {
        return "";
    }
    return s.substr(dau, s.find_last_not_of(" \t\r") - dau + 1);
}

long long nhapSo(const std::string& nhac, long long nho, long long lon)
{
    while (true)
    {
        std::istringstream in(nhapChuoi(nhac));
        long long n;
        char du;
        if ((in >> n) && !(in >> du) && n >= nho && n <= lon)
        {
            return n;
        }
        std::cout << "Nhap so nguyen trong [" << nho << ", " << lon << "].\n";
    }
}
