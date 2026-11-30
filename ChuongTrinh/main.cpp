#include "SanPham.h"
#include "HoaDon.h"
#include "ThongKe.h"
#include "LuuTru.h"
#include "TienIch.h"
#include "Demo.h"
#include <iostream>
#include <stdexcept>
#ifdef _WIN32
#define NOMINMAX
#include <windows.h>
#endif

int main(int argc, char* argv[])
{
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif
    if (argc == 2 && std::string(argv[1]) == "--demo")
    {
        return chayDemo() ? 0 : 1;
    }
    if (argc > 2 || (argc == 2 && std::string(argv[1]).find("--") == 0))
    {
        std::cout << "Cach dung: SieuThi.exe [duong_dan_file] hoac SieuThi.exe "
                     "--demo\n";
        return 1;
    }
    std::filesystem::path file =
        argc == 2 ? std::filesystem::u8path(argv[1]) : "data/SieuThi.txt";
    DanhSachSanPham sp;
    DanhSachHoaDon hd;
    std::string loi;
    int ketQua = 0;
    try
    {
        if (std::filesystem::exists(file))
        {
            if (!docDuLieu(file, sp, hd, loi))
            {
                std::cout << "Khong nap duoc du lieu: " << loi
                          << "\nHay sua file hoac chon file khac.\n";
                giaiPhongHoaDon(hd);
                giaiPhongSanPham(sp);
                return 1;
            }
            std::cout << "Da nap " << demSanPham(sp) << " san pham, "
                      << demHoaDon(hd) << " hoa don.\n";
        }
        else
        {
            std::cout << "Chua co file. Bat dau voi danh sach rong.\n";
        }
        while (true)
        {
            std::cout << "\nQUAN LY BAN HANG SIEU THI - CHU DE 02\n";
            std::cout << "1. San pham\n";
            std::cout << "2. Hoa don\n";
            std::cout << "3. Thong ke\n";
            std::cout << "4. Luu du lieu\n";
            std::cout << "5. Doc lai file (bo thay doi chua luu)\n";
            std::cout << "6. Chay minh hoa tren du lieu rieng\n";
            std::cout << "0. Luu va thoat\n";
            int c = static_cast<int>(nhapSo("Chon: ", 0, 6));
            if (c == 1)
            {
                menuSanPham(sp, hd);
            }
            if (c == 2)
            {
                menuHoaDon(hd, sp);
            }
            if (c == 3)
            {
                menuThongKe(sp, hd);
            }
            if (c == 4 || c == 0)
            {
                if (luuDuLieu(file, sp, hd, loi))
                {
                    std::cout << "Da luu du lieu.\n";
                    if (c == 0)
                    {
                        break;
                    }
                }
                else
                {
                    std::cout << loi
                              << "\nChon luu lai sau khi khac phuc loi.\n";
                }
            }
            if (c == 5 &&
                nhapChuoi("Nhap DOC de bo thay doi va doc lai: ") == "DOC")
            {
                std::cout << (docDuLieu(file, sp, hd, loi) ? "Da doc lai."
                                                           : loi)
                          << '\n';
            }
            if (c == 6)
            {
                std::cout << (chayDemo() ? "Minh hoa thanh cong.\n"
                                         : "Minh hoa co loi.\n");
            }
        }
    }
    catch (const std::runtime_error& e)
    {
        // EOF khi dong console/het dau vao: luu nhung hoa don da hoan thanh.
        std::cout << '\n' << e.what() << '\n';
        if (!luuDuLieu(file, sp, hd, loi))
        {
            std::cout << loi << '\n';
            ketQua = 1;
        }
        else
        {
            std::cout << "Da luu du lieu truoc khi dung.\n";
        }
    }
    catch (const std::exception& e)
    {
        std::cerr << "Loi he thong: " << e.what() << '\n';
        ketQua = 1;
    }
    giaiPhongHoaDon(hd);
    giaiPhongSanPham(sp);
    return ketQua;
}
