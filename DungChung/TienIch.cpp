#include "TienIch.h"

bool maHopLe(const std::string& ma)
{
    if (ma.empty() || ma.size() > 20)
    {
        return false;
    }
    return ma.find(' ') == std::string::npos;
}

bool chuoiHopLe(const std::string& s)
{
    // Hop le khi co it nhat mot ky tu khac dau cach.
    return s.find_first_not_of(' ') != std::string::npos;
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
    int d = std::stoi(ngay.substr(0, 2));
    int m = std::stoi(ngay.substr(3, 2));
    int y = std::stoi(ngay.substr(6, 4));
    if (m < 1 || m > 12 || d < 1)
    {
        return false;
    }
    int soNgay[] = {0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (y % 400 == 0 || (y % 4 == 0 && y % 100 != 0))
    {
        soNgay[2] = 29; // nam nhuan
    }
    return d <= soNgay[m];
}

int khoaNgay(const std::string& ngay)
{
    int d = std::stoi(ngay.substr(0, 2));
    int m = std::stoi(ngay.substr(3, 2));
    int y = std::stoi(ngay.substr(6, 4));
    return y * 10000 + m * 100 + d;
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
