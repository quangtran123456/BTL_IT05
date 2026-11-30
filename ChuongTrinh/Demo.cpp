#include "Demo.h"
#include "SanPham.h"
#include "HoaDon.h"
#include "ThongKe.h"
#include "LuuTru.h"
#include <iostream>

bool chayDemo()
{
    DanhSachSanPham sp;
    DanhSachHoaDon hd;
    std::string loi;
    bool ok = true;
    std::cout << "\n=== MINH HOA CAC CHUC NANG TREN DU LIEU RIENG ===\n";
    SanPham mau[] = {{"SP01", "Sua tuoi", "Do uong", "Hop", 30000, 10},
                     {"SP02", "Banh quy", "Thuc pham", "Goi", 20000, 5},
                     {"SP03", "Gao", "Thuc pham", "Kg", 25000, 20},
                     {"SP04", "Nuoc suoi", "Do uong", "Chai", 10000, 1},
                     {"SP05", "Dau goi", "Hoa pham", "Chai", 60000, 4},
                     {"SP06", "Sua chua", "Thuc pham", "Hop", 10000, 10}};
    for (const SanPham& x : mau)
    {
        ok = themSanPham(sp, x, loi) && ok;
    }
    for (int i = 1; i <= 3; ++i)
    {
        HoaDon x;
        x.ma = "HD0" + std::to_string(i);
        x.ngay = i == 1 ? "01/11/2026" : "02/11/2026";
        if (i == 1)
        {
            ok = themDong(x, sp, "SP01", 2, loi) && ok;
            ok = themDong(x, sp, "SP02", 1, loi) && ok;
        }
        else
        {
            ok = themDong(x, sp, i == 2 ? "SP05" : "SP04", 1, loi) && ok;
        }
        ok = themHoaDon(hd, sp, x, loi) && ok;
        giaiPhongChiTiet(x);
    }
    std::cout << "\n1. NHAP VA IN HAI DANH SACH\n";
    inDanhSachSanPham(sp);
    inDanhSachHoaDon(hd);
    std::cout << "\n2. BON YEU CAU TIM KIEM\n";
    if (timSanPham(sp, "SP01"))
    {
        inSanPham(timSanPham(sp, "SP01")->data);
    }
    timTheoTen(sp, "Sua");
    if (timHoaDon(hd, "HD01"))
    {
        inHoaDon(timHoaDon(hd, "HD01")->data);
    }
    timTheoNgay(hd, "02/11/2026");
    for (int k = 1; k <= 4; ++k)
    {
        std::cout << "\n3. SAP XEP TANG THEO TIEU CHI " << k << '\n';
        sapXepSanPham(sp, k);
        inDanhSachSanPham(sp);
    }
    std::cout << "\n4. BON CUC TRI (SP CAO, SP THAP, HD LON, HD NHO)\n";
    sanPhamGiaCucTri(sp, true);
    sanPhamGiaCucTri(sp, false);
    hoaDonCucTri(hd, true);
    hoaDonCucTri(hd, false);
    std::cout << "\n5. NAM PHEP TONG TRUNG BINH DEM\n";
    inThongKeTongHop(sp, hd);
    std::cout << "\n6. NAM THONG KE DIEU KIEN\nTon < 5\n";
    tonDuoiNguong(sp, 5);
    std::cout << "Het hang\n";
    hetHang(sp);
    std::cout << "Gia [10000,25000]\n";
    giaTrongKhoang(sp, 10000, 25000);
    std::cout << "Hoa don > 60000\n";
    hoaDonTrenNguong(hd, 60000);
    long long tong;
    ok = doanhThuTheoNgay(hd, "02/11/2026", "02/11/2026", tong) && ok;
    std::cout << "Doanh thu 02/11/2026: " << tong << '\n';
    std::cout << "\n7. THEM SUA XOA SAN PHAM VA HOA DON\n";
    SanPham moi{"SP07", "Keo", "Thuc pham", "Goi", 5000, 10};
    ok = themSanPham(sp, moi, loi) && ok;
    moi.ten = "Keo sua";
    ok = suaSanPham(sp, hd, "SP07", moi, loi) && ok;
    HoaDon x;
    x.ma = "HD04";
    x.ngay = "03/11/2026";
    ok = themDong(x, sp, "SP07", 2, loi) && ok;
    ok = themHoaDon(hd, sp, x, loi) && ok;
    x.ma = "HD04";
    x.ngay = "04/11/2026";
    ok = themDong(x, sp, "SP07", 3, loi, &timHoaDon(hd, "HD04")->data) && ok;
    ok = suaHoaDon(hd, sp, "HD04", x, loi) && ok;
    if (timHoaDon(hd, "HD04"))
    {
        inHoaDon(timHoaDon(hd, "HD04")->data);
    }
    ok = xoaHoaDon(hd, sp, "HD04", loi) && ok;
    ok = xoaSanPham(sp, hd, "SP07", loi) && ok;
    giaiPhongChiTiet(x);
    std::cout << "Da xoa HD04, hoan kho, xoa SP07.\n";
    std::cout << "\n8. LUU VA DOC LAI FILE RIENG build/demo/SieuThi.txt\n";
    ok = luuDuLieu("build/demo/SieuThi.txt", sp, hd, loi) && ok;
    ok = docDuLieu("build/demo/SieuThi.txt", sp, hd, loi) && ok;
    inThongKeTongHop(sp, hd);
    std::cout << (ok ? "DEMO PASS\n" : "DEMO FAIL: " + loi + "\n");
    giaiPhongHoaDon(hd);
    giaiPhongSanPham(sp);
    return ok;
}
