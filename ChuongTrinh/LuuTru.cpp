#include "LuuTru.h"
#include "TienIch.h"
#include <fstream>
#include <system_error>
#ifdef _WIN32
#define NOMINMAX
#include <windows.h>
#endif

// Dinh dang co so luong tung khoi, chuoi trong dau ngoac kep.
static bool docNoiDung(std::istream& in, DanhSachSanPham& sp,
                       DanhSachHoaDon& hd, std::string& loi)
{
    std::string nhan;
    int phienBan;
    if (!(in >> nhan >> phienBan) || nhan != "SIEUTHI" || phienBan != 1)
    {
        loi = "Sai tieu de hoac phien ban file.";
        return false;
    }
    if (!docSanPham(in, sp, loi) || !docHoaDon(in, hd, sp, loi))
    {
        return false;
    }
    if (!(in >> nhan) || nhan != "END")
    {
        loi = "Thieu dau ket thuc END.";
        return false;
    }
    if (in >> nhan)
    {
        loi = "Co du lieu thua sau END.";
        return false;
    }
    if (!in.eof())
    {
        loi = "Loi khi doc file.";
        return false;
    }
    return true;
}

bool docDuLieu(const std::filesystem::path& file, DanhSachSanPham& sp,
               DanhSachHoaDon& hd, std::string& loi)
{
    loi.clear();
    std::ifstream in(file);
    if (!in)
    {
        loi = "Khong mo duoc file de doc.";
        return false;
    }
    DanhSachSanPham spTam;
    DanhSachHoaDon hdTam;
    bool ok = docNoiDung(in, spTam, hdTam, loi);
    if (ok)
    {
        giaiPhongHoaDon(hd);
        giaiPhongSanPham(sp);
        sp.head = spTam.head;
        hd.head = hdTam.head;
        spTam.head = nullptr;
        hdTam.head = nullptr;
    }
    giaiPhongHoaDon(hdTam);
    giaiPhongSanPham(spTam);
    return ok;
}

bool luuDuLieu(const std::filesystem::path& file, const DanhSachSanPham& sp,
               const DanhSachHoaDon& hd, std::string& loi)
{
    loi.clear();
    // Kiem tra du lieu truoc khi tao file tam.
    if (demSanPham(sp) > MAX_DOI_TUONG || demHoaDon(hd) > MAX_DOI_TUONG)
    {
        loi = "Qua nhieu doi tuong.";
        return false;
    }
    for (NodeSanPham* p = sp.head; p; p = p->next)
    {
        if (!sanPhamHopLe(p->data))
        {
            loi = "San pham khong hop le.";
            return false;
        }
        for (NodeSanPham* q = p->next; q; q = q->next)
        {
            if (p->data.ma == q->data.ma)
            {
                loi = "Trung ma san pham.";
                return false;
            }
        }
    }
    for (NodeHoaDon* p = hd.head; p; p = p->next)
    {
        if (!hoaDonHopLe(p->data, sp, loi))
        {
            return false;
        }
        for (NodeHoaDon* q = p->next; q; q = q->next)
        {
            if (p->data.ma == q->data.ma)
            {
                loi = "Trung ma hoa don.";
                return false;
            }
        }
    }
    std::error_code ec;
    if (!file.parent_path().empty())
    {
        std::filesystem::create_directories(file.parent_path(), ec);
    }
    if (ec)
    {
        loi = "Khong tao duoc thu muc du lieu.";
        return false;
    }
    std::filesystem::path tam = file;
    tam += ".tmp";
    std::ofstream out(tam, std::ios::trunc);
    if (!out)
    {
        loi = "Khong tao duoc file tam.";
        return false;
    }
    out << "SIEUTHI 1\n";
    ghiSanPham(out, sp);
    ghiHoaDon(out, hd);
    out << "END\n";
    out.close();
    if (!out)
    {
        loi = "Ghi file that bai; giu nguyen file cu.";
        std::filesystem::remove(tam, ec);
        return false;
    }
    // Thay mot file duy nhat sau khi ghi thanh cong tat ca cac khoi.
#ifdef _WIN32
    if (!MoveFileExW(tam.c_str(), file.c_str(),
                     MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH))
    {
        ec = std::error_code(static_cast<int>(GetLastError()),
                             std::system_category());
    }
#else
    std::filesystem::rename(tam, file, ec);
#endif
    if (ec)
    {
        loi = "Khong thay duoc file du lieu; giu nguyen file cu.";
        std::filesystem::remove(tam, ec);
        return false;
    }
    return true;
}
