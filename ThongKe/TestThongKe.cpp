#include "Test.h"
#include <sstream>

void testThongKe()
{
    DanhSachSanPham sp;
    DanhSachHoaDon hd;
    long long tong;
    std::string loi;
    kiemTra(tongDoanhThu(hd) == 0 && trungBinhHoaDon(hd) == 0 &&
                tongTonKho(sp) == 0,
            "TK01", "Danh sach rong tra 0 khong chia cho 0");
    kiemTra(sanPhamGiaCucTri(sp, true) == 0 && hoaDonCucTri(hd, false) == 0,
            "TK02", "Cuc tri danh sach rong an toan");
    taoMau(sp, hd);
    kiemTra(tongDoanhThu(hd) == 150000, "TK03", "Tong doanh thu 150000");
    kiemTra(tongTonKho(sp) == 45, "TK04", "Tong ton kho 45");
    kiemTra(trungBinhHoaDon(hd) == 50000, "TK05", "Trung binh 50000");
    kiemTra(demSanPham(sp) == 6 && demHoaDon(hd) == 3, "TK06",
            "Dem 6 ma san pham va 3 hoa don");
    kiemTra(sanPhamGiaCucTri(sp, true) == 1 && sanPhamGiaCucTri(sp, false) == 2,
            "TK07", "Gia cao SP05 va hai gia thap SP04 SP06");
    kiemTra(hoaDonCucTri(hd, true) == 1 && hoaDonCucTri(hd, false) == 1, "TK08",
            "Hoa don lon HD01 va nho HD03");
    kiemTra(tonDuoiNguong(sp, 5) == 3 && tonDuoiNguong(sp, 0) == 0, "TK09",
            "Ton < 5 co 3 ket qua va bien 0");
    kiemTra(hetHang(sp) == 1, "TK10", "Het hang chi co SP04");
    kiemTra(giaTrongKhoang(sp, 10000, 25000) == 4, "TK11",
            "Khoang gia gom ca hai dau co 4 ket qua");
    kiemTra(giaTrongKhoang(sp, 25000, 10000) == -1, "TK12",
            "Tu choi khoang gia dao nguoc");
    kiemTra(hoaDonTrenNguong(hd, 60000) == 1, "TK13",
            "Lon hon 60000 chi HD01 khong lay HD02 bang nguong");
    kiemTra(doanhThuTheoNgay(hd, "02/11/2026", "02/11/2026", tong) &&
                tong == 70000,
            "TK14", "Khoang ngay gom hai dau doanh thu 70000");
    kiemTra(!doanhThuTheoNgay(hd, "03/11/2026", "01/11/2026", tong) &&
                !doanhThuTheoNgay(hd, "31/02/2026", "01/11/2026", tong),
            "TK15", "Chan ngay dao nguoc va ngay sai");
    kiemTra(doanhThuTheoNgay(hd, "01/01/2025", "31/12/2025", tong) && tong == 0,
            "TK16", "Khoang khong co hoa don tra 0");
    HoaDon x;
    x.ma = "HD04";
    x.ngay = "01/12/2026";
    themDong(x, sp, "SP06", 1, loi);
    themHoaDon(hd, sp, x, loi);
    kiemTra(hoaDonCucTri(hd, false) == 2, "TK17",
            "In tat ca hoa don dong hang nho nhat");
    kiemTra(doanhThuTheoNgay(hd, "30/11/2026", "01/12/2026", tong) &&
                tong == 10000,
            "TK18", "So sanh ngay qua ranh gioi thang");
    std::ostringstream out;
    int n = sanPhamGiaCucTri(sp, false, out);
    kiemTra(n == 2 && out.str().find("SP04") != std::string::npos &&
                out.str().find("SP06") != std::string::npos,
            "TK19", "Dau ra cua so giu du hai san pham dong gia thap nhat");
    out.str("");
    inThongKeTongHop(sp, hd, out);
    kiemTra(out.str().find("Tong doanh thu: 160000") != std::string::npos &&
                out.str().find("So hoa don: 4") != std::string::npos,
            "TK20",
            "Dau ra cua so dung du lieu dang dung sau khi them hoa don");
    giaiPhongHoaDon(hd);
    giaiPhongSanPham(sp);
}
