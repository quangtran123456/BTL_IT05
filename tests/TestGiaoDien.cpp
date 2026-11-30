// Ban kiem thu tao cac control that nhung khong mo cua so len man hinh.
// Chi ban build co KIEM_THU_GIAO_DIEN moi tu dong dong y va ghi loi vao chuoi.
#include "GiaoDien.h"
#include <fstream>

static int truot = 0;
static std::ofstream logTest;

static void kiem(bool dung, const char* ma, const char* noiDung)
{
    logTest << ma << '\t' << (dung ? "PASS" : "FAIL") << '\t' << noiDung
            << '\n';
    if (!dung)
    {
        ++truot;
    }
}

static void bam(int id)
{
    loiGiaoDien.clear();
    SendMessageW(cuaSoChinh, WM_COMMAND, MAKEWPARAM(id, BN_CLICKED), 0);
}

static void dien(HWND trang, int id, const char* chu)
{
    dienO(GetDlgItem(trang, id), chu);
}

static void chonMa(HWND bang, const wchar_t* ma)
{
    LVFINDINFOW find = {};
    find.flags = LVFI_STRING;
    find.psz = ma;
    int dong = ListView_FindItem(bang, -1, &find);
    ListView_SetItemState(bang, dong, LVIS_SELECTED, LVIS_SELECTED);
}

int kiemThuCuaSo(HWND sp, HWND hd, HWND tk)
{
    logTest.open("docs/KetQuaGiaoDien.tsv");
    logTest << "Ma\tKet qua\tNoi dung kiem tra\n";
    kiem(ListView_GetItemCount(GetDlgItem(sp, 150)) == 6, "GD01",
         "Nap 6 san pham len bang");
    bam(3);
    kiem(docO(GetDlgItem(tk, 313)).find("150000") != std::string::npos, "GD02",
         "Chuyen trang thong ke hien doanh thu mau");
    bam(1);
    dien(sp, 120, "SP07");
    dien(sp, 121, "Keo");
    dien(sp, 122, "Thuc pham");
    dien(sp, 123, "Goi");
    dien(sp, 124, "5000");
    dien(sp, 125, "10");
    bam(104);
    NodeSanPham* moi = timSanPham(dsSanPham, "SP07");
    kiem(moi && moi->data.tonKho == 10 && daThayDoi, "GD03",
         "Nut Them tao node san pham va danh dau chua luu");
    dien(sp, 110, "SP07");
    bam(100);
    kiem(ListView_GetItemCount(GetDlgItem(sp, 150)) == 1, "GD04",
         "Tim ma loc dung mot dong");
    bam(101);
    bam(2);
    dien(hd, 211, "HD07");
    dien(hd, 212, "30/11/2026");
    SendMessageW(GetDlgItem(hd, 213), CB_SETCURSEL, 6, 0);
    dien(hd, 214, "3");
    bam(203);
    kiem(moi && moi->data.tonKho == 10 && coNhapHoaDon(), "GD05",
         "Them dong vao nhap chua tru kho");
    bam(205);
    NodeHoaDon* ban = timHoaDon(dsHoaDon, "HD07");
    kiem(ban && ban->data.tongTien == 15000 && moi->data.tonKho == 7, "GD06",
         "Nut Them HD ghi tien va tru kho mot lan");
    chonMa(GetDlgItem(hd, 250), L"HD07");
    chonMa(GetDlgItem(hd, 251), L"SP07");
    bam(204);
    dien(hd, 214, "5");
    bam(203);
    bam(206);
    ban = timHoaDon(dsHoaDon, "HD07");
    kiem(ban && ban->data.tongTien == 25000 && moi->data.tonKho == 5, "GD07",
         "Sua HD tu 3 thanh 5 chi tru them 2");
    bam(202);
    dien(hd, 211, "HD08");
    dien(hd, 212, "30/11/2026");
    dien(hd, 214, "99");
    bam(203);
    bam(205);
    kiem(!loiGiaoDien.empty() && !timHoaDon(dsHoaDon, "HD08") &&
             moi->data.tonKho == 5,
         "GD08", "Vuot kho bao loi va khong ghi mot phan");
    bam(202);
    chonMa(GetDlgItem(hd, 250), L"HD07");
    bam(207);
    kiem(!timHoaDon(dsHoaDon, "HD07") && moi->data.tonKho == 10, "GD09",
         "Huy HD07 hoan dung kho ve 10");
    bam(1);
    chonMa(GetDlgItem(sp, 150), L"SP01");
    bam(106);
    kiem(!loiGiaoDien.empty() && timSanPham(dsSanPham, "SP01"), "GD10",
         "Cam xoa san pham da duoc ban");
    bam(103);
    dien(sp, 120, "SP08");
    dien(sp, 121, "Keo 2");
    dien(sp, 122, "Thuc pham");
    dien(sp, 123, "Goi");
    dien(sp, 124, "12abc");
    dien(sp, 125, "1");
    bam(104);
    kiem(!loiGiaoDien.empty() && !timSanPham(dsSanPham, "SP08"), "GD11",
         "O so tu choi chuoi 12abc");
    bam(3);
    SendMessageW(GetDlgItem(tk, 310), CB_SETCURSEL, 9, 0);
    dien(tk, 311, "02/11/2026");
    dien(tk, 312, "02/11/2026");
    bam(301);
    kiem(docO(GetDlgItem(tk, 313)).find("70000") != std::string::npos, "GD12",
         "Doanh thu khoang ngay hien 70000");
    dien(tk, 311, "31/02/2026");
    bam(301);
    kiem(!loiGiaoDien.empty(), "GD13", "Thong ke tu choi ngay khong ton tai");
    bam(4);
    kiem(!daThayDoi && loiGiaoDien.empty(), "GD14",
         "Nut Luu ghi file va bo dau chua luu");
    moi->data.tonKho = 1;
    bam(5);
    moi = timSanPham(dsSanPham, "SP07");
    kiem(moi && moi->data.tonKho == 10 && !coNhapHoaDon(), "GD15",
         "Doc lai file kho van 10 khong tru lan hai va don nhap");
    logTest.close();
    return truot == 0 ? 0 : 1;
}
