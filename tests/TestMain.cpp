#include "Test.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <stdexcept>

static int dat = 0, truot = 0;
static std::ofstream bang;

void kiemTra(bool dung, const std::string& ma, const std::string& moTa)
{
    if (dung)
    {
        ++dat;
    }
    else
    {
        ++truot;
    }
    std::cout << (dung ? "[PASS] " : "[FAIL] ") << ma << " " << moTa << '\n';
    bang << ma << '\t' << (dung ? "PASS" : "FAIL") << '\t' << moTa << '\n';
}

void taoMau(DanhSachSanPham& sp, DanhSachHoaDon& hd)
{
    std::string loi;
    if (!docDuLieu("data/SieuThi.txt", sp, hd, loi))
    {
        throw std::runtime_error(loi);
    }
}

std::string chupDuLieu(const DanhSachSanPham& sp, const DanhSachHoaDon& hd)
{
    std::ostringstream out;
    for (NodeSanPham* p = sp.head; p; p = p->next)
    {
        out << std::quoted(p->data.ma) << std::quoted(p->data.ten)
            << std::quoted(p->data.loai) << std::quoted(p->data.donVi) << ' '
            << p->data.donGia << ' ' << p->data.tonKho << '\n';
    }
    for (NodeHoaDon* p = hd.head; p; p = p->next)
    {
        out << std::quoted(p->data.ma) << std::quoted(p->data.ngay) << ' '
            << p->data.tongTien << '\n';
        for (NodeChiTiet* q = p->data.chiTiet; q; q = q->next)
        {
            out << std::quoted(q->data.maSP) << std::quoted(q->data.tenSP)
                << ' ' << q->data.donGia << ' ' << q->data.soLuong << '\n';
        }
    }
    return out.str();
}

int main(int argc, char* argv[])
{
    std::filesystem::create_directories("build/test-output");
    std::string module = argc == 2 ? argv[1] : "TatCa";
    if (argc > 2 ||
        (module != "TatCa" && module != "SanPham" && module != "HoaDon" &&
         module != "ThongKe" && module != "LuuTru"))
    {
        std::cout << "KiemThu.exe [TatCa|SanPham|HoaDon|ThongKe|LuuTru]\n";
        return 1;
    }
    bang.open("build/test-output/ket_qua_" + module + ".tsv");
    bang << "Ma\tKet qua\tNoi dung kiem tra\n";
    try
    {
        if (module == "TatCa" || module == "SanPham")
        {
            testSanPham();
        }
        if (module == "TatCa" || module == "HoaDon")
        {
            testHoaDon();
        }
        if (module == "TatCa" || module == "ThongKe")
        {
            testThongKe();
        }
        if (module == "TatCa" || module == "LuuTru")
        {
            testLuuTru();
        }
    }
    catch (const std::exception& e)
    {
        kiemTra(false, "SYSTEM", e.what());
    }
    std::cout << "\nKET QUA: " << dat << " PASS, " << truot << " FAIL\n";
    return truot ? 1 : 0;
}
