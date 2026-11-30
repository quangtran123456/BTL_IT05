#include "GiaoDien.h"
#include <shellapi.h>
#include <sstream>

#ifdef _MSC_VER
#pragma comment(                                                               \
        linker,                                                                \
            "/manifestdependency:\"type='win32' name='Microsoft.Windows.Common-Controls' version='6.0.0.0' processorArchitecture='*' publicKeyToken='6595b64144ccf1df' language='*'\"")
#endif

DanhSachSanPham dsSanPham;
DanhSachHoaDon dsHoaDon;
HWND cuaSoChinh = nullptr;
HFONT phongChu = nullptr;
bool daThayDoi = false;
static HWND cacTrang[3] = {};
static HWND trangThai = nullptr;
static std::filesystem::path fileDuLieu;
#ifdef KIEM_THU_GIAO_DIEN
std::string loiGiaoDien;
#endif

std::wstring sangRong(const std::string& chu)
{
    int n = MultiByteToWideChar(CP_UTF8, 0, chu.c_str(), -1, nullptr, 0);
    std::wstring ketQua(n, L'\0');
    MultiByteToWideChar(CP_UTF8, 0, chu.c_str(), -1, ketQua.data(), n);
    ketQua.resize(n > 0 ? n - 1 : 0);
    return ketQua;
}

std::string sangUTF8(const std::wstring& chu)
{
    int n = WideCharToMultiByte(CP_UTF8, 0, chu.c_str(), -1, nullptr, 0,
                                nullptr, nullptr);
    std::string ketQua(n, '\0');
    WideCharToMultiByte(CP_UTF8, 0, chu.c_str(), -1, ketQua.data(), n, nullptr,
                        nullptr);
    ketQua.resize(n > 0 ? n - 1 : 0);
    return ketQua;
}

HWND taoDieuKhien(HWND cha, const wchar_t* lop, const wchar_t* chu, int id,
                  int x, int y, int rong, int cao, DWORD kieu)
{
    HWND o = CreateWindowExW(0, lop, chu, WS_CHILD | WS_VISIBLE | kieu, x, y,
                             rong, cao, cha,
                             reinterpret_cast<HMENU>(static_cast<INT_PTR>(id)),
                             GetModuleHandleW(nullptr), nullptr);
    SendMessageW(o, WM_SETFONT, reinterpret_cast<WPARAM>(phongChu), TRUE);
    return o;
}

HWND taoNhan(HWND cha, const wchar_t* chu, int x, int y, int rong)
{
    return taoDieuKhien(cha, L"STATIC", chu, 0, x, y, rong, 24);
}

HWND taoO(HWND cha, int id, int x, int y, int rong, int gioiHan)
{
    HWND o = taoDieuKhien(cha, L"EDIT", L"", id, x, y, rong, 28,
                          WS_BORDER | WS_TABSTOP | ES_AUTOHSCROLL);
    SendMessageW(o, EM_SETLIMITTEXT, gioiHan, 0);
    return o;
}

HWND taoNut(HWND cha, const wchar_t* chu, int id, int x, int y, int rong)
{
    return taoDieuKhien(cha, L"BUTTON", chu, id, x, y, rong, 30,
                        WS_TABSTOP | BS_PUSHBUTTON);
}

HWND taoBang(HWND cha, int id, int x, int y, int rong, int cao)
{
    HWND bang = taoDieuKhien(cha, WC_LISTVIEWW, L"", id, x, y, rong, cao,
                             WS_BORDER | WS_TABSTOP | LVS_REPORT |
                                 LVS_SINGLESEL | LVS_SHOWSELALWAYS);
    ListView_SetExtendedListViewStyle(
        bang, LVS_EX_FULLROWSELECT | LVS_EX_GRIDLINES | LVS_EX_DOUBLEBUFFER);
    return bang;
}

void themCot(HWND bang, int cot, const wchar_t* ten, int rong)
{
    LVCOLUMNW c = {};
    c.mask = LVCF_TEXT | LVCF_WIDTH;
    c.pszText = const_cast<wchar_t*>(ten);
    c.cx = rong;
    ListView_InsertColumn(bang, cot, &c);
}

void datO(HWND bang, int dong, int cot, const std::string& chu)
{
    std::wstring text = sangRong(chu);
    if (cot == 0)
    {
        LVITEMW item = {};
        item.mask = LVIF_TEXT;
        item.iItem = dong;
        item.pszText = text.data();
        ListView_InsertItem(bang, &item);
    }
    else
    {
        ListView_SetItemText(bang, dong, cot, text.data());
    }
}

std::string docO(HWND o)
{
    int n = GetWindowTextLengthW(o);
    std::wstring chu(n + 1, L'\0');
    GetWindowTextW(o, chu.data(), n + 1);
    chu.resize(n);
    return sangUTF8(chu);
}

void dienO(HWND o, const std::string& chu)
{
    SetWindowTextW(o, sangRong(chu).c_str());
}

bool docSo(HWND o, long long nho, long long lon, long long& so)
{
    std::istringstream in(docO(o));
    char du;
    if (!(in >> so) || (in >> du) || so < nho || so > lon)
    {
        baoLoi("Nhap so nguyen trong khoang " + std::to_string(nho) + " den " +
               std::to_string(lon) + ".");
        SetFocus(o);
        return false;
    }
    return true;
}

int luaChon(HWND hop)
{
    return static_cast<int>(SendMessageW(hop, CB_GETCURSEL, 0, 0));
}

void themLuaChon(HWND hop, const wchar_t* chu)
{
    SendMessageW(hop, CB_ADDSTRING, 0, reinterpret_cast<LPARAM>(chu));
    if (luaChon(hop) == CB_ERR)
    {
        SendMessageW(hop, CB_SETCURSEL, 0, 0);
    }
}

std::string maDongChon(HWND bang)
{
    int dong = ListView_GetNextItem(bang, -1, LVNI_SELECTED);
    if (dong < 0)
    {
        return "";
    }
    wchar_t ma[32] = {};
    ListView_GetItemText(bang, dong, 0, ma, 32);
    return sangUTF8(ma);
}

void baoLoi(const std::string& loi)
{
#ifdef KIEM_THU_GIAO_DIEN
    loiGiaoDien = loi;
#else
    MessageBoxW(cuaSoChinh, sangRong(loi).c_str(), L"Kiểm tra dữ liệu",
                MB_OK | MB_ICONWARNING);
#endif
}

bool hoi(const wchar_t* chu)
{
#ifdef KIEM_THU_GIAO_DIEN
    (void)chu;
    return true;
#else
    return MessageBoxW(cuaSoChinh, chu, L"Xác nhận",
                       MB_YESNO | MB_ICONQUESTION) == IDYES;
#endif
}

void baoDaSua(const wchar_t* chu)
{
    daThayDoi = true;
    SetWindowTextW(trangThai, chu);
    SetWindowTextW(cuaSoChinh, L"* Quản lý bán hàng siêu thị | BTL IT05 đề 02");
}

static bool luuFile()
{
    std::string loi;
    if (!luuDuLieu(fileDuLieu, dsSanPham, dsHoaDon, loi))
    {
        baoLoi(loi);
        return false;
    }
    daThayDoi = false;
    SetWindowTextW(cuaSoChinh, L"Quản lý bán hàng siêu thị | BTL IT05 đề 02");
    SetWindowTextW(trangThai, L"Đã lưu sản phẩm, hóa đơn và tồn kho vào file.");
    return true;
}

static LRESULT CALLBACK xuLyTrang(HWND hwnd, UINT msg, WPARAM w, LPARAM l)
{
    if (msg == WM_COMMAND || msg == WM_NOTIFY)
    {
        return SendMessageW(GetParent(hwnd), msg, w, l);
    }
    return DefWindowProcW(hwnd, msg, w, l);
}

static LRESULT CALLBACK xuLyCuaSo(HWND hwnd, UINT msg, WPARAM w, LPARAM l)
{
    if (msg == WM_COMMAND)
    {
        int id = LOWORD(w);
        if (HIWORD(w) != BN_CLICKED)
        {
            return 0;
        }
        if (id >= 1 && id <= 3)
        {
            for (int i = 0; i < 3; ++i)
            {
                ShowWindow(cacTrang[i], i == id - 1 ? SW_SHOW : SW_HIDE);
            }
            if (id == 1)
            {
                napBangSanPham();
            }
            if (id == 2)
            {
                napChonSanPham();
            }
            if (id == 3)
            {
                xuLyThongKe(300);
            }
        }
        else if (id == 4)
        {
            luuFile();
        }
        else if (id == 5)
        {
            if (!hoi(L"Đọc lại file sẽ bỏ thay đổi chưa lưu và bản nháp hóa "
                     L"đơn. Tiếp tục?"))
            {
                return 0;
            }
            std::string loi;
            if (!docDuLieu(fileDuLieu, dsSanPham, dsHoaDon, loi))
            {
                baoLoi(loi);
                return 0;
            }
            boNhapHoaDon();
            napBangSanPham();
            napBangHoaDon();
            napChonSanPham();
            xuLyThongKe(300);
            daThayDoi = false;
            SetWindowTextW(hwnd, L"Quản lý bán hàng siêu thị | BTL IT05 đề 02");
            SetWindowTextW(trangThai, L"Đã đọc lại file thành công.");
        }
        else if (id >= 100 && id < 200)
        {
            xuLySanPham(id);
        }
        else if (id >= 200 && id < 300)
        {
            xuLyHoaDon(id);
        }
        else if (id >= 300 && id < 400)
        {
            xuLyThongKe(id);
        }
        return 0;
    }
    if (msg == WM_NOTIFY)
    {
        NMHDR* tin = reinterpret_cast<NMHDR*>(l);
        if (tin->code == LVN_ITEMCHANGED)
        {
            NMLISTVIEW* dong = reinterpret_cast<NMLISTVIEW*>(l);
            if ((dong->uNewState & LVIS_SELECTED) &&
                !(dong->uOldState & LVIS_SELECTED))
            {
                if (tin->idFrom == 150)
                {
                    chonSanPham();
                }
                if (tin->idFrom == 250)
                {
                    chonHoaDon();
                }
                if (tin->idFrom == 251)
                {
                    chonDongHoaDon();
                }
            }
        }
        return 0;
    }
    if (msg == WM_CLOSE)
    {
        if (coNhapHoaDon() &&
            !hoi(L"Bản nháp hóa đơn chưa ghi sẽ bị bỏ. Tiếp tục đóng?"))
        {
            return 0;
        }
        if (daThayDoi)
        {
            int chon = MessageBoxW(hwnd, L"Lưu thay đổi trước khi thoát?",
                                   L"Dữ liệu chưa lưu",
                                   MB_YESNOCANCEL | MB_ICONQUESTION);
            if (chon == IDCANCEL || (chon == IDYES && !luuFile()))
            {
                return 0;
            }
        }
        DestroyWindow(hwnd);
        return 0;
    }
    if (msg == WM_DESTROY)
    {
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProcW(hwnd, msg, w, l);
}

int WINAPI WinMain(HINSTANCE instance, HINSTANCE, LPSTR, int hienThi)
{
    int soThamSo = 0;
    LPWSTR* thamSo = CommandLineToArgvW(GetCommandLineW(), &soThamSo);
    wchar_t duongDan[32768] = {};
    GetModuleFileNameW(nullptr, duongDan, 32768);
    fileDuLieu = std::filesystem::path(duongDan).parent_path().parent_path() /
                 L"data/SieuThi.txt";
    if (soThamSo == 2)
    {
        fileDuLieu = thamSo[1];
    }
    LocalFree(thamSo);
#ifdef KIEM_THU_GIAO_DIEN
    std::filesystem::path mau = fileDuLieu;
    fileDuLieu = "build/test-gui-auto/SieuThi.txt";
    std::filesystem::create_directories(fileDuLieu.parent_path());
    std::filesystem::copy_file(
        mau, fileDuLieu, std::filesystem::copy_options::overwrite_existing);
#endif
    if (soThamSo > 2)
    {
        baoLoi("Cach dung: SieuThiGiaoDien.exe [duong_dan_file]");
        return 1;
    }
    std::string loi;
    if (std::filesystem::exists(fileDuLieu) &&
        !docDuLieu(fileDuLieu, dsSanPham, dsHoaDon, loi))
    {
        baoLoi("Khong nap duoc file: " + loi);
        return 1;
    }
    INITCOMMONCONTROLSEX controls = {sizeof(controls), ICC_LISTVIEW_CLASSES};
    InitCommonControlsEx(&controls);
    phongChu =
        CreateFontW(-16, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
                    DEFAULT_CHARSET, 0, 0, CLEARTYPE_QUALITY, 0, L"Segoe UI");
    WNDCLASSW lop = {};
    lop.lpfnWndProc = xuLyCuaSo;
    lop.hInstance = instance;
    lop.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    lop.hbrBackground = reinterpret_cast<HBRUSH>(COLOR_BTNFACE + 1);
    lop.lpszClassName = L"SieuThiBTL";
    RegisterClassW(&lop);
    lop.lpfnWndProc = xuLyTrang;
    lop.lpszClassName = L"TrangBTL";
    RegisterClassW(&lop);
    RECT khung = {0, 0, 1040, 690};
    DWORD kieu = WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX;
    AdjustWindowRect(&khung, kieu, FALSE);
    cuaSoChinh = CreateWindowExW(
        WS_EX_CONTROLPARENT, L"SieuThiBTL",
        L"Quản lý bán hàng siêu thị | BTL IT05 đề 02", kieu, CW_USEDEFAULT,
        CW_USEDEFAULT, khung.right - khung.left, khung.bottom - khung.top,
        nullptr, nullptr, instance, nullptr);
    if (!cuaSoChinh)
    {
        giaiPhongHoaDon(dsHoaDon);
        giaiPhongSanPham(dsSanPham);
        DeleteObject(phongChu);
        return 1;
    }
    taoNhan(cuaSoChinh, L"QUẢN LÝ BÁN HÀNG SIÊU THỊ", 18, 12, 600);
    taoNut(cuaSoChinh, L"Sản phẩm", 1, 18, 43, 140);
    taoNut(cuaSoChinh, L"Hóa đơn", 2, 168, 43, 140);
    taoNut(cuaSoChinh, L"Thống kê", 3, 318, 43, 140);
    taoNut(cuaSoChinh, L"Lưu dữ liệu", 4, 740, 43, 130);
    taoNut(cuaSoChinh, L"Đọc lại file", 5, 882, 43, 140);
    taoNhan(cuaSoChinh, fileDuLieu.c_str(), 18, 81, 1000);
    for (int i = 0; i < 3; ++i)
    {
        cacTrang[i] = CreateWindowExW(WS_EX_CONTROLPARENT, L"TrangBTL", L"",
                                      WS_CHILD, 0, 112, 1040, 532, cuaSoChinh,
                                      nullptr, instance, nullptr);
    }
    taoTrangSanPham(cacTrang[0]);
    taoTrangHoaDon(cacTrang[1]);
    taoTrangThongKe(cacTrang[2]);
    trangThai =
        taoNhan(cuaSoChinh, L"Sẵn sàng. Chọn dòng trong bảng để xem hoặc sửa.",
                18, 655, 1000);
    ShowWindow(cacTrang[0], SW_SHOW);
#ifdef KIEM_THU_GIAO_DIEN
    int ketQuaTest = kiemThuCuaSo(cacTrang[0], cacTrang[1], cacTrang[2]);
    boNhapHoaDon();
    giaiPhongHoaDon(dsHoaDon);
    giaiPhongSanPham(dsSanPham);
    DestroyWindow(cuaSoChinh);
    DeleteObject(phongChu);
    return ketQuaTest;
#endif
    ShowWindow(cuaSoChinh, hienThi);
    MSG msg = {};
    while (GetMessageW(&msg, nullptr, 0, 0) > 0)
    {
        if (!IsDialogMessageW(cuaSoChinh, &msg))
        {
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
        }
    }
    boNhapHoaDon();
    giaiPhongHoaDon(dsHoaDon);
    giaiPhongSanPham(dsSanPham);
    DeleteObject(phongChu);
    return static_cast<int>(msg.wParam);
}
