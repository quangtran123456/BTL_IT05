#include "HoaDon.h"
#include "TienIch.h"
#include <iomanip>

NodeHoaDon* timHoaDon(const DanhSachHoaDon& ds, const std::string& ma)
{
    for (NodeHoaDon* p = ds.head; p != nullptr; p = p->next)
    {
        if (p->data.ma == ma)
        {
            return p;
        }
    }
    return nullptr;
}

NodeChiTiet* timChiTiet(const HoaDon& hd, const std::string& maSP)
{
    for (NodeChiTiet* p = hd.chiTiet; p != nullptr; p = p->next)
    {
        if (p->data.maSP == maSP)
        {
            return p;
        }
    }
    return nullptr;
}

int demHoaDon(const DanhSachHoaDon& ds)
{
    int n = 0;
    for (NodeHoaDon* p = ds.head; p != nullptr; p = p->next)
    {
        ++n;
    }
    return n;
}

bool daDuocBan(const DanhSachHoaDon& ds, const std::string& maSP)
{
    for (NodeHoaDon* p = ds.head; p != nullptr; p = p->next)
    {
        if (timChiTiet(p->data, maSP) != nullptr)
        {
            return true;
        }
    }
    return false;
}

// Noi mot dong hang vao cuoi danh sach chi tiet va cong vao tong tien.
void themChiTiet(HoaDon& hd, const ChiTietHoaDon& ct)
{
    NodeChiTiet* node = new NodeChiTiet{ct, nullptr};
    if (hd.chiTiet == nullptr)
    {
        hd.chiTiet = node;
    }
    else
    {
        NodeChiTiet* p = hd.chiTiet;
        while (p->next != nullptr)
        {
            p = p->next;
        }
        p->next = node;
    }
    hd.tongTien += ct.donGia * ct.soLuong;
}

// Them dong hang theo ma san pham, lay ten va gia hien tai cua san pham.
bool themDong(HoaDon& hd, const DanhSachSanPham& sp, const std::string& maSP,
              int soLuong, std::string& loi)
{
    NodeSanPham* p = timSanPham(sp, maSP);
    if (p == nullptr)
    {
        loi = "Khong co ma san pham nay.";
        return false;
    }
    if (soLuong <= 0)
    {
        loi = "So luong phai lon hon 0.";
        return false;
    }
    if (timChiTiet(hd, maSP) != nullptr)
    {
        loi = "San pham da co trong hoa don.";
        return false;
    }
    ChiTietHoaDon ct;
    ct.maSP = maSP;
    ct.tenSP = p->data.ten;
    ct.donGia = p->data.donGia;
    ct.soLuong = soLuong;
    themChiTiet(hd, ct);
    return true;
}

bool xoaDong(HoaDon& hd, const std::string& maSP)
{
    NodeChiTiet* truoc = nullptr;
    NodeChiTiet* p = hd.chiTiet;
    while (p != nullptr && p->data.maSP != maSP)
    {
        truoc = p;
        p = p->next;
    }
    if (p == nullptr)
    {
        return false;
    }
    if (truoc == nullptr)
    {
        hd.chiTiet = p->next;
    }
    else
    {
        truoc->next = p->next;
    }
    hd.tongTien -= p->data.donGia * p->data.soLuong;
    delete p;
    return true;
}

void giaiPhongChiTiet(HoaDon& hd)
{
    while (hd.chiTiet != nullptr)
    {
        NodeChiTiet* p = hd.chiTiet;
        hd.chiTiet = p->next;
        delete p;
    }
    hd.tongTien = 0;
}

static bool hoaDonHopLe(const HoaDon& hd, std::string& loi)
{
    if (!maHopLe(hd.ma))
    {
        loi = "Ma hoa don khong hop le.";
        return false;
    }
    if (!ngayHopLe(hd.ngay))
    {
        loi = "Ngay phai dung dang dd/mm/yyyy.";
        return false;
    }
    if (hd.chiTiet == nullptr)
    {
        loi = "Hoa don phai co it nhat mot dong hang.";
        return false;
    }
    return true;
}

// Kiem tra kho con du hang cho tat ca dong hang cua hoa don.
static bool duHang(const DanhSachSanPham& sp, const HoaDon& hd,
                   std::string& loi)
{
    for (NodeChiTiet* q = hd.chiTiet; q != nullptr; q = q->next)
    {
        NodeSanPham* p = timSanPham(sp, q->data.maSP);
        if (p == nullptr)
        {
            loi = "San pham " + q->data.maSP + " khong con trong danh sach.";
            return false;
        }
        if (p->data.tonKho < q->data.soLuong)
        {
            loi = "Khong du hang: " + q->data.maSP;
            return false;
        }
    }
    return true;
}

// Ban hang: tru so luong cua tung dong hang khoi ton kho.
static void truKho(DanhSachSanPham& sp, const HoaDon& hd)
{
    for (NodeChiTiet* q = hd.chiTiet; q != nullptr; q = q->next)
    {
        timSanPham(sp, q->data.maSP)->data.tonKho -= q->data.soLuong;
    }
}

// Huy ban: cong tra so luong cua tung dong hang vao ton kho.
static void hoanKho(DanhSachSanPham& sp, const HoaDon& hd)
{
    for (NodeChiTiet* q = hd.chiTiet; q != nullptr; q = q->next)
    {
        timSanPham(sp, q->data.maSP)->data.tonKho += q->data.soLuong;
    }
}

bool themHoaDon(DanhSachHoaDon& ds, DanhSachSanPham& sp, HoaDon& moi,
                std::string& loi)
{
    if (!hoaDonHopLe(moi, loi))
    {
        return false;
    }
    if (timHoaDon(ds, moi.ma) != nullptr)
    {
        loi = "Trung ma hoa don.";
        return false;
    }
    if (!duHang(sp, moi, loi))
    {
        return false;
    }
    truKho(sp, moi);
    NodeHoaDon* node = new NodeHoaDon{moi, nullptr};
    if (ds.head == nullptr)
    {
        ds.head = node;
    }
    else
    {
        NodeHoaDon* p = ds.head;
        while (p->next != nullptr)
        {
            p = p->next;
        }
        p->next = node;
    }
    // Cac dong hang da thuoc ve node moi, ban nhap khong giu nua.
    moi.chiTiet = nullptr;
    moi.tongTien = 0;
    return true;
}

// Sua hoa don: tra hang cua hoa don cu ve kho, roi ban lai theo hoa don moi.
bool suaHoaDon(DanhSachHoaDon& ds, DanhSachSanPham& sp, const std::string& maCu,
               HoaDon& moi, std::string& loi)
{
    NodeHoaDon* p = timHoaDon(ds, maCu);
    if (p == nullptr)
    {
        loi = "Khong tim thay hoa don.";
        return false;
    }
    if (!hoaDonHopLe(moi, loi))
    {
        return false;
    }
    if (moi.ma != maCu && timHoaDon(ds, moi.ma) != nullptr)
    {
        loi = "Trung ma hoa don.";
        return false;
    }
    hoanKho(sp, p->data);
    if (!duHang(sp, moi, loi))
    {
        truKho(sp, p->data); // khong du hang thi tra kho ve nhu cu
        return false;
    }
    truKho(sp, moi);
    giaiPhongChiTiet(p->data);
    p->data = moi;
    moi.chiTiet = nullptr;
    moi.tongTien = 0;
    return true;
}

bool xoaHoaDon(DanhSachHoaDon& ds, DanhSachSanPham& sp, const std::string& ma,
               std::string& loi)
{
    NodeHoaDon* truoc = nullptr;
    NodeHoaDon* p = ds.head;
    while (p != nullptr && p->data.ma != ma)
    {
        truoc = p;
        p = p->next;
    }
    if (p == nullptr)
    {
        loi = "Khong tim thay hoa don.";
        return false;
    }
    hoanKho(sp, p->data);
    if (truoc == nullptr)
    {
        ds.head = p->next;
    }
    else
    {
        truoc->next = p->next;
    }
    giaiPhongChiTiet(p->data);
    delete p;
    return true;
}

bool hoaDonKhop(const HoaDon& hd, int kieuTim, const std::string& tuKhoa)
{
    if (kieuTim == 0)
    {
        return hd.ma == tuKhoa;
    }
    return hd.ngay == tuKhoa;
}

void inHoaDon(const HoaDon& hd, std::ostream& out)
{
    out << "Hoa don " << hd.ma << " | " << hd.ngay << '\n';
    for (NodeChiTiet* p = hd.chiTiet; p != nullptr; p = p->next)
    {
        out << "  " << p->data.maSP << " | " << p->data.tenSP << " | "
            << p->data.soLuong << " x " << p->data.donGia << " = "
            << p->data.soLuong * p->data.donGia << '\n';
    }
    out << "Tong tien: " << hd.tongTien << " VND\n";
}

void giaiPhongHoaDon(DanhSachHoaDon& ds)
{
    while (ds.head != nullptr)
    {
        NodeHoaDon* p = ds.head;
        ds.head = p->next;
        giaiPhongChiTiet(p->data);
        delete p;
    }
}

// Dinh dang: HOADON n, moi hoa don co dong "ma" "ngay" soDong, sau do soDong
// dong "maSP" "tenSP" donGia soLuong.
bool docHoaDon(std::istream& in, DanhSachHoaDon& ds, const DanhSachSanPham& sp,
               std::string& loi)
{
    std::string nhan;
    int n;
    if (!(in >> nhan >> n) || nhan != "HOADON" || n < 0)
    {
        loi = "Khoi HOADON khong hop le.";
        return false;
    }
    for (int i = 0; i < n; ++i)
    {
        HoaDon x;
        int soDong;
        if (!(in >> std::quoted(x.ma) >> std::quoted(x.ngay) >> soDong))
        {
            loi = "Thieu hoac sai thong tin hoa don.";
            return false;
        }
        for (int j = 0; j < soDong; ++j)
        {
            ChiTietHoaDon ct;
            if (!(in >> std::quoted(ct.maSP) >> std::quoted(ct.tenSP) >>
                  ct.donGia >> ct.soLuong) ||
                timSanPham(sp, ct.maSP) == nullptr || ct.soLuong <= 0)
            {
                loi = "Sai chi tiet cua hoa don " + x.ma + ".";
                giaiPhongChiTiet(x);
                return false;
            }
            themChiTiet(x, ct);
        }
        if (timHoaDon(ds, x.ma) != nullptr)
        {
            loi = "Trung ma hoa don " + x.ma + ".";
            giaiPhongChiTiet(x);
            return false;
        }
        if (!hoaDonHopLe(x, loi))
        {
            giaiPhongChiTiet(x);
            return false;
        }
        NodeHoaDon* node = new NodeHoaDon{x, nullptr};
        if (ds.head == nullptr)
        {
            ds.head = node;
        }
        else
        {
            NodeHoaDon* p = ds.head;
            while (p->next != nullptr)
            {
                p = p->next;
            }
            p->next = node;
        }
    }
    return true;
}

void ghiHoaDon(std::ostream& out, const DanhSachHoaDon& ds)
{
    out << "HOADON " << demHoaDon(ds) << '\n';
    for (NodeHoaDon* p = ds.head; p != nullptr; p = p->next)
    {
        int soDong = 0;
        for (NodeChiTiet* q = p->data.chiTiet; q != nullptr; q = q->next)
        {
            ++soDong;
        }
        out << std::quoted(p->data.ma) << ' ' << std::quoted(p->data.ngay)
            << ' ' << soDong << '\n';
        for (NodeChiTiet* q = p->data.chiTiet; q != nullptr; q = q->next)
        {
            out << std::quoted(q->data.maSP) << ' '
                << std::quoted(q->data.tenSP) << ' ' << q->data.donGia << ' '
                << q->data.soLuong << '\n';
        }
    }
}
