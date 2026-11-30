#include "Test.h"

void testSanPham()
{
    DanhSachSanPham sp;
    DanhSachHoaDon hd;
    std::string loi;
    kiemTra(!timSanPham(sp, "X") && demSanPham(sp) == 0, "SP01",
            "Tim va dem danh sach rong");
    SanPham a{"A", "Sua A", "Do uong", "Hop", 10000, 10};
    SanPham b{"B", "Banh B", "Thuc pham", "Goi", 30000, 5};
    SanPham c{"C", "Keo C", "Thuc pham", "Goi", 20000, 8};
    kiemTra(themSanPham(sp, c, loi) && themSanPham(sp, a, loi) &&
                themSanPham(sp, b, loi),
            "SP02", "Them dau va cuoi danh sach");
    kiemTra(!themSanPham(sp, a, loi) && demSanPham(sp) == 3, "SP03",
            "Tu choi trung ma");
    SanPham x = a;
    x.donGia = -1;
    kiemTra(!themSanPham(sp, x, loi), "SP04", "Tu choi gia am");
    x = a;
    x.ma = "bad code";
    kiemTra(!themSanPham(sp, x, loi), "SP05", "Tu choi ma co khoang trang");
    x = a;
    x.ma = "D";
    x.tonKho = -1;
    kiemTra(!themSanPham(sp, x, loi), "SP06", "Tu choi ton am");
    x = a;
    x.ma = "D";
    x.ten = "   ";
    kiemTra(!themSanPham(sp, x, loi), "SP07", "Tu choi ten rong");
    kiemTra(timTheoTen(sp, "sUA") == 1 && timTheoTen(sp, "zzz") == 0, "SP08",
            "Tim ten mot phan khong phan biet chu ASCII");
    const char* tangDung[] = {"ABC", "BCA", "ACB", "BCA"};
    const char* giamDung[] = {"CBA", "ACB", "BCA", "ACB"};
    for (int k = 1; k <= 4; ++k)
    {
        sapXepSanPham(sp, k, true);
        std::string thuTu;
        for (NodeSanPham* p = sp.head; p; p = p->next)
        {
            thuTu += p->data.ma;
        }
        kiemTra(thuTu == tangDung[k - 1], "SP_SORT_UP_" + std::to_string(k),
                "Sap xep tang dung toan bo danh sach");
        sapXepSanPham(sp, k, false);
        thuTu.clear();
        for (NodeSanPham* p = sp.head; p; p = p->next)
        {
            thuTu += p->data.ma;
        }
        kiemTra(thuTu == giamDung[k - 1], "SP_SORT_DOWN_" + std::to_string(k),
                "Sap xep giam dung toan bo danh sach");
    }
    x = a;
    x.ma = "D";
    x.ten = "Sua moi";
    kiemTra(suaSanPham(sp, hd, "A", x, loi) && !timSanPham(sp, "A") &&
                timSanPham(sp, "D"),
            "SP09", "Sua ten va doi ma chua ban");
    x.ma = "B";
    kiemTra(!suaSanPham(sp, hd, "D", x, loi), "SP10",
            "Doi ma trung bi tu choi");
    kiemTra(xoaSanPham(sp, hd, sp.head->data.ma, loi), "SP11", "Xoa node dau");
    NodeSanPham* cuoiNode = sp.head;
    while (cuoiNode->next)
    {
        cuoiNode = cuoiNode->next;
    }
    kiemTra(xoaSanPham(sp, hd, cuoiNode->data.ma, loi), "SP12",
            "Xoa node cuoi");
    kiemTra(!xoaSanPham(sp, hd, "ZZ", loi), "SP13", "Xoa ma khong ton tai");
    giaiPhongSanPham(sp);
    kiemTra(sp.head == nullptr, "SP14", "Giai phong tra head ve nullptr");
    taoMau(sp, hd);
    x = timSanPham(sp, "SP01")->data;
    x.ma = "MOI";
    kiemTra(!suaSanPham(sp, hd, "SP01", x, loi) &&
                !xoaSanPham(sp, hd, "SP01", loi),
            "SP15", "Chan doi ma va xoa san pham da ban");
    x = timSanPham(sp, "SP01")->data;
    x.donGia = 35000;
    kiemTra(suaSanPham(sp, hd, "SP01", x, loi) &&
                timChiTiet(hd.head->data, "SP01")->data.donGia == 30000,
            "SP16", "Doi gia hien tai khong doi gia lich su");
    kiemTra(ngayHopLe("29/02/2024") && !ngayHopLe("29/02/2025") &&
                !ngayHopLe("29/02/1900") && ngayHopLe("29/02/2000"),
            "DATE01", "Ngay nam nhuan va nam the ky");
    kiemTra(!ngayHopLe("31/04/2026") && !ngayHopLe("1/11/2026") &&
                !ngayHopLe("00/00/2026"),
            "DATE02", "Ngay sai va sai dinh dang");
    x = {"MAX", "Gioi han", "Loai", "Don vi", MAX_DON_GIA, MAX_SO_LUONG};
    kiemTra(themSanPham(sp, x, loi), "SP17",
            "Chap nhan dung bien gia va so luong");
    x.ma = "OVER";
    x.donGia = MAX_DON_GIA + 1;
    kiemTra(!themSanPham(sp, x, loi), "SP18", "Tu choi gia vuot gioi han");
    x.donGia = 1;
    x.tonKho = MAX_SO_LUONG + 1;
    kiemTra(!themSanPham(sp, x, loi), "SP19", "Tu choi ton vuot gioi han");
    giaiPhongHoaDon(hd);
    giaiPhongSanPham(sp);
}
