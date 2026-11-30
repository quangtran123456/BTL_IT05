"""Chay tu thu muc goc: python tools/kiem_thu_console.py. Khong sua data/SieuThi.txt."""
from pathlib import Path
import hashlib
import json
import shutil
import subprocess

ROOT = Path(__file__).resolve().parents[1]
OUT = ROOT / 'build' / 'test-console'
OUT.mkdir(parents=True, exist_ok=True)
EXE = ROOT / 'build' / 'SieuThi.exe'
SOURCE = ROOT / 'data' / 'SieuThi.txt'
source_hash = hashlib.sha256(SOURCE.read_bytes()).hexdigest()
results = []


def run(test_id, title, text, expected=(), fresh=False, corrupt=False, args=None, exit_code=0):
    folder = OUT / test_id
    folder.mkdir(exist_ok=True)
    target = folder / 'SieuThi.txt'
    if target.exists():
        target.unlink()
    if not fresh:
        shutil.copyfile(SOURCE, target)
    if corrupt:
        target.write_text('SIEUTHI SAI\n', encoding='utf-8')
    before = target.read_bytes() if target.exists() else b''
    cmd = [str(EXE), *(args if args is not None else [str(target)])]
    proc = subprocess.run(cmd, input=text, encoding='utf-8', errors='replace',
                          capture_output=True, cwd=ROOT, timeout=15)
    actual = proc.stdout + proc.stderr
    (folder / 'input.txt').write_text(text, encoding='utf-8')
    (folder / 'output.txt').write_text(actual, encoding='utf-8')
    ok = proc.returncode == exit_code and all(s in actual for s in expected)
    if corrupt:
        ok = ok and target.read_bytes() == before
    results.append({'id': test_id, 'noi_dung': title, 'ket_qua': 'PASS' if ok else 'FAIL',
                    'exit_code': proc.returncode, 'dau_ra_can_co': list(expected)})
    print(('PASS ' if ok else 'FAIL ') + test_id + ' ' + title)


run('UI01', 'Nap du lieu va thong ke tong hop', '3\n5\n0\n0\n',
    ['Tong doanh thu: 150000', 'Tong ton kho: 45', 'Trung binh hoa don: 50000.00', 'So ma san pham: 6', 'So hoa don: 3'])
run('UI02', 'File moi va danh sach rong', '1\n2\n0\n2\n2\n0\n3\n5\n0\n0\n',
    ['Chua co file', 'Danh sach san pham rong', 'Danh sach hoa don rong', 'Trung binh hoa don: 0.00'], fresh=True)
run('UI03', 'Nhap chu va so ngoai menu roi nhap lai', 'abc\n999\n3.14\n0\n',
    ['Nhap so nguyen trong [0, 6]', 'Da luu du lieu'])
run('UI04', 'Them sua xoa san pham qua menu',
    '1\n3\nSP07\nKeo\nThuc pham\nGoi\n5000\n10\n4\nSP07\nSP07\nKeo sua\nThuc pham\nGoi\n6000\n12\n6\nSP07\n5\nSP07\n0\n0\n',
    ['Da them.', 'Da sua.', 'Keo sua', 'Gia: 6000 | Ton: 12', 'Da xoa.'])
run('UI05', 'Them sua xoa hoa don qua menu',
    '2\n3\nHD04\n03/11/2026\n1\nSP01\n3\n4\nHD04\nHD04\n04/11/2026\n1\nSP01\n4\n6\nHD04\n5\nHD04\n0\n3\n5\n0\n0\n',
    ['Da ghi nhan hoa don.', 'Tong tien: 120000', 'Da xoa va hoan kho.', 'Tong ton kho: 45'])
run('UI06', 'Hoa don het hang khong duoc ghi nhan',
    '2\n3\nHD04\n03/11/2026\n2\nSP01\n1\nSP04\n1\n0\n3\n5\n0\n0\n',
    ['Khong du hang', 'Tong ton kho: 45', 'So hoa don: 3'])
run('UI07', 'EOF giua hoa don bo ban nhap va luu du lieu da hoan thanh',
    '2\n3\nHD04\n03/11/2026\n2\nSP01\n1\n', ['Ket thuc nhap (EOF)', 'Da luu du lieu truoc khi dung.'])
saved = (OUT / 'UI07' / 'SieuThi.txt').read_text(encoding='utf-8')
results[-1]['ket_qua'] = 'PASS' if results[-1]['ket_qua'] == 'PASS' and '"HD04"' not in saved and 'HOADON 3' in saved else 'FAIL'
run('UI08', 'File hong khi khoi dong duoc giu nguyen', '', ['Khong nap duoc du lieu'], corrupt=True, exit_code=1)
run('UI09', 'Minh hoa goi lan luot day du chuc nang', '', ['DEMO PASS', 'Tong ton kho: 45'], args=['--demo'])
run('UI10', 'Bao sai tham so dong lenh', '', ['Cach dung:'], args=['--sai'], exit_code=1)
run('UI11', 'Khoang ngay sai va khoang gia dao nguoc',
    '3\n10\n31/02/2026\n01/11/2026\n8\n30000\n10000\n0\n0\n',
    ['Khoang ngay khong hop le.', 'Khoang gia bi dao nguoc.'])
run('UI12', 'Huy nhap hoa don bang ma 0',
    '2\n3\nHD04\n03/11/2026\n1\n0\n0\n3\n5\n0\n0\n',
    ['Da huy.', 'Tong ton kho: 45', 'So hoa don: 3'])
run('UI13', 'Lan luot chon ca muoi muc thong ke',
    '3\n1\n2\n3\n4\n5\n6\n5\n7\n8\n10000\n25000\n9\n60000\n10\n02/11/2026\n02/11/2026\n0\n0\n',
    ['SP05 | Dau goi', 'SP04 | Nuoc suoi', 'SP06 | Sua chua',
     'Hoa don HD01', 'Hoa don HD03', 'So ket qua: 3', 'So ket qua: 4',
     'Tong doanh thu: 150000', 'Doanh thu: 70000'])
assert hashlib.sha256(SOURCE.read_bytes()).hexdigest() == source_hash, 'Du lieu mau da bi thay doi'
(ROOT / 'docs' / 'KetQuaConsole.json').write_text(json.dumps(results, ensure_ascii=False, indent=2), encoding='utf-8')
print(f"KET QUA: {sum(x['ket_qua']=='PASS' for x in results)}/{len(results)} PASS")
raise SystemExit(any(x['ket_qua'] != 'PASS' for x in results))
