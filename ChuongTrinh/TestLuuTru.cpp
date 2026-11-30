#include "Test.h"
#include <fstream>

void testLuuTru()
{
    DanhSachSanPham sp;
    DanhSachHoaDon hd;
    std::string loi;
    const std::string file = "build/test-output/SieuThi.txt";
    kiemTra(luuDuLieu(file, sp, hd, loi) && docDuLieu(file, sp, hd, loi) &&
                !sp.head && !hd.head,
            "FILE01", "Luu va doc du lieu rong");
    taoMau(sp, hd);
    std::string truoc = chupDuLieu(sp, hd);
    kiemTra(luuDuLieu(file, sp, hd, loi) && docDuLieu(file, sp, hd, loi) &&
                chupDuLieu(sp, hd) == truoc,
            "FILE02", "Luu doc khop tat ca truong khong tru kho lan hai");
    kiemTra(luuDuLieu(file, sp, hd, loi) && docDuLieu(file, sp, hd, loi) &&
                chupDuLieu(sp, hd) == truoc,
            "FILE03", "Ghi de file cu va nap nhieu lan khong nhan doi");
    SanPham x{"SP07", "Ten \"co ngoac\" va \\", "Loai", "Hop", 10000, 1};
    themSanPham(sp, x, loi);
    truoc = chupDuLieu(sp, hd);
    kiemTra(luuDuLieu(file, sp, hd, loi) && docDuLieu(file, sp, hd, loi) &&
                chupDuLieu(sp, hd) == truoc,
            "FILE04",
            "Chuoi co dau ngoac kep va gach cheo nguoc duoc bao toan");
    const char* hong[] = {
        "SIEUTHI 2\nSANPHAM 0\nHOADON 0\nEND\n",
        "SIEUTHI 1\nSANPHAM -1\nHOADON 0\nEND\n",
        "SIEUTHI 1\nSANPHAM 1\n\"SP01\"",
        "SIEUTHI 1\nSANPHAM 1\n\"A\" \"A\" \"L\" \"D\" -1 0\nHOADON 0\nEND\n",
        "SIEUTHI 1\nSANPHAM 0\nHOADON 1\n\"H\" \"01/11/2026\" 100 1\n\"X\" "
        "\"X\" 100 1\nEND\n",
        "SIEUTHI 1\nSANPHAM 0\nHOADON 0\nEND\nTHUA\n",
        "SIEUTHI 1\nSANPHAM 0\nHOADON 0\n",
        "SIEUTHI 1\nSANPHAM 2\n\"A\" \"A\" \"L\" \"D\" 100 0\n\"A\" \"A\" "
        "\"L\" \"D\" 100 0\nHOADON 0\nEND\n",
        "SIEUTHI 1\nSANPHAM 1\n\"A\" \"A\" \"L\" \"D\" 100 0\nHOADON 1\n\"H\" "
        "\"01/11/2026\" 999 1\n\"A\" \"A\" 100 1\nEND\n",
        "SIEUTHI 1\nSANPHAM 1\n\"A\" \"A\" \"L\" \"D\" 100 0\nHOADON 1\n\"H\" "
        "\"01/11/2026\" 200 2\n\"A\" \"A\" 100 1\n\"A\" \"A\" 100 1\nEND\n"};
    for (int i = 0; i < 10; ++i)
    {
        std::ofstream out("build/test-output/hong.txt");
        out << hong[i];
        out.close();
        kiemTra(!docDuLieu("build/test-output/hong.txt", sp, hd, loi) &&
                    chupDuLieu(sp, hd) == truoc,
                "FILE_BAD_" + std::to_string(i + 1),
                "File sai bi tu choi va giu nguyen du lieu dang co");
    }
    kiemTra(!docDuLieu("build/test-output/khong_co.txt", sp, hd, loi) &&
                chupDuLieu(sp, hd) == truoc,
            "FILE05", "File khong ton tai khong lam mat du lieu");
    std::ofstream block("build/test-output/chan");
    block << "file";
    block.close();
    kiemTra(!luuDuLieu("build/test-output/chan/SieuThi.txt", sp, hd, loi),
            "FILE06", "Loi ghi do duong dan la file duoc bao that bai");
    // Tong tien sai phai bi tu choi ca khi doc va khi luu.
    hd.head->data.tongTien += 1;
    kiemTra(!luuDuLieu(file, sp, hd, loi), "FILE07", "Khong luu tong tien sai");
    hd.head->data.tongTien -= 1;
    DanhSachSanPham sp2;
    DanhSachHoaDon hd2;
    kiemTra(docDuLieu(file, sp2, hd2, loi) && chupDuLieu(sp2, hd2) == truoc,
            "FILE08", "File cu van nguyen sau khi luu that bai");
    giaiPhongHoaDon(hd2);
    giaiPhongSanPham(sp2);
    giaiPhongHoaDon(hd);
    giaiPhongSanPham(sp);
}
