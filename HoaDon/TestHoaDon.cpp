#include "Test.h"

void testHoaDon()
{
    DanhSachSanPham sp;
    DanhSachHoaDon hd;
    std::string loi;
    taoMau(sp, hd);
    HoaDon x;
    x.ma = "HD04";
    x.ngay = "03/11/2026";
    kiemTra(!themDong(x, sp, "SP99", 1, loi) &&
                !themDong(x, sp, "SP01", 0, loi),
            "HD01", "Tu choi ma sai va so luong 0");
    kiemTra(themDong(x, sp, "SP01", 3, loi) && !themDong(x, sp, "SP01", 1, loi),
            "HD02", "Them dong va chan trung san pham");
    kiemTra(themHoaDon(hd, sp, x, loi) && x.chiTiet == nullptr &&
                timSanPham(sp, "SP01")->data.tonKho == 5,
            "HD03", "Ban 3 hop kho 8 thanh 5 va chuyen quyen so huu");
    std::string truoc = chupDuLieu(sp, hd);
    x.ma = "HD04";
    x.ngay = "03/11/2026";
    themDong(x, sp, "SP02", 1, loi);
    kiemTra(!themHoaDon(hd, sp, x, loi) && chupDuLieu(sp, hd) == truoc, "HD04",
            "Trung ma hoa don khong doi kho");
    giaiPhongChiTiet(x);
    x.ma = "HD05";
    x.ngay = "03/11/2026";
    themDong(x, sp, "SP02", 1, loi);
    themDong(x, sp, "SP04", 1, loi);
    kiemTra(!themHoaDon(hd, sp, x, loi) && chupDuLieu(sp, hd) == truoc, "HD05",
            "Dong sau het hang thi ca hoa don khong thay doi");
    giaiPhongChiTiet(x);
    x.ma = "HD05";
    x.ngay = "31/02/2026";
    themDong(x, sp, "SP02", 1, loi);
    kiemTra(!themHoaDon(hd, sp, x, loi) && chupDuLieu(sp, hd) == truoc, "HD06",
            "Ngay sai thi khong tru kho");
    giaiPhongChiTiet(x);
    x.ma = "HD05";
    x.ngay = "03/11/2026";
    kiemTra(!themHoaDon(hd, sp, x, loi), "HD07",
            "Tu choi hoa don khong co chi tiet");
    x.ma = "HD04";
    x.ngay = "04/11/2026";
    themDong(x, sp, "SP01", 6, loi, &timHoaDon(hd, "HD04")->data);
    kiemTra(suaHoaDon(hd, sp, "HD04", x, loi) &&
                timSanPham(sp, "SP01")->data.tonKho == 2,
            "HD08", "Sua 3 thanh 6 chi tru them 3");
    x.ma = "HD04";
    x.ngay = "04/11/2026";
    themDong(x, sp, "SP01", 9, loi, &timHoaDon(hd, "HD04")->data);
    truoc = chupDuLieu(sp, hd);
    kiemTra(!suaHoaDon(hd, sp, "HD04", x, loi) && chupDuLieu(sp, hd) == truoc,
            "HD09", "Sua qua tong hang san co khong doi du lieu");
    giaiPhongChiTiet(x);
    SanPham moi = timSanPham(sp, "SP01")->data;
    moi.donGia = 99000;
    suaSanPham(sp, hd, "SP01", moi, loi);
    x.ma = "HD04";
    x.ngay = "04/11/2026";
    themDong(x, sp, "SP01", 2, loi, &timHoaDon(hd, "HD04")->data);
    kiemTra(x.tongTien == 60000 && suaHoaDon(hd, sp, "HD04", x, loi) &&
                timSanPham(sp, "SP01")->data.tonKho == 6,
            "HD10", "Sua giam so luong hoan kho va giu gia cu 30000");
    x.ma = "HD04";
    x.ngay = "04/11/2026";
    themDong(x, sp, "SP02", 2, loi, &timHoaDon(hd, "HD04")->data);
    kiemTra(suaHoaDon(hd, sp, "HD04", x, loi) &&
                timSanPham(sp, "SP01")->data.tonKho == 8 &&
                timSanPham(sp, "SP02")->data.tonKho == 2,
            "HD11", "Thay san pham hoan SP01 va tru SP02");
    kiemTra(xoaHoaDon(hd, sp, "HD04", loi) &&
                timSanPham(sp, "SP02")->data.tonKho == 4,
            "HD12", "Xoa hoa don hoan dung ton kho");
    kiemTra(!xoaHoaDon(hd, sp, "HD99", loi), "HD13",
            "Xoa hoa don khong ton tai");
    kiemTra(timTheoNgay(hd, "02/11/2026") == 2 &&
                timTheoNgay(hd, "04/11/2026") == 0,
            "HD14", "Tim ngay tra du hoa don");
    x.ma = "HD01";
    x.ngay = "01/11/2026";
    themDong(x, sp, "SP01", 1,
             loi); // Khong truyen cu: gia 99000, phai bi tu choi khi sua.
    truoc = chupDuLieu(sp, hd);
    kiemTra(!suaHoaDon(hd, sp, "HD01", x, loi) && chupDuLieu(sp, hd) == truoc,
            "HD15", "Chan thay gia lich su bang gia hien tai");
    giaiPhongChiTiet(x);
    timSanPham(sp, "SP01")->data.tonKho = MAX_SO_LUONG;
    truoc = chupDuLieu(sp, hd);
    kiemTra(!xoaHoaDon(hd, sp, "HD01", loi) && chupDuLieu(sp, hd) == truoc,
            "HD16", "Hoan kho vuot gioi han bi tu choi toan bo");
    giaiPhongHoaDon(hd);
    giaiPhongSanPham(sp);
}
