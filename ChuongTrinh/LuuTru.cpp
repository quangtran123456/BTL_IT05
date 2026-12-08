#include "LuuTru.h"
#include <fstream>

bool docDuLieu(const std::filesystem::path& file, DanhSachSanPham& sp,
               DanhSachHoaDon& hd, std::string& loi)
{
    std::ifstream in(file);
    if (!in)
    {
        loi = "Khong mo duoc file de doc.";
        return false;
    }
    // Doc vao danh sach tam. File loi thi du lieu dang dung khong bi mat.
    DanhSachSanPham spTam;
    DanhSachHoaDon hdTam;
    if (!docSanPham(in, spTam, loi) || !docHoaDon(in, hdTam, spTam, loi))
    {
        giaiPhongHoaDon(hdTam);
        giaiPhongSanPham(spTam);
        return false;
    }
    giaiPhongHoaDon(hd);
    giaiPhongSanPham(sp);
    sp = spTam;
    hd = hdTam;
    return true;
}

bool luuDuLieu(const std::filesystem::path& file, const DanhSachSanPham& sp,
               const DanhSachHoaDon& hd, std::string& loi)
{
    std::ofstream out(file);
    if (!out)
    {
        loi = "Khong mo duoc file de ghi.";
        return false;
    }
    ghiSanPham(out, sp);
    ghiHoaDon(out, hd);
    return true;
}
