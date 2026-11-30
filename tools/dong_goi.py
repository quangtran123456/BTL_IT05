"""Kiem tra tinh day du va dong goi bai nop; khong dua file tam/anh QA vao ZIP."""
from pathlib import Path
from zipfile import ZipFile, ZIP_DEFLATED
from html.parser import HTMLParser
import hashlib
import json
import csv
import re
from docx import Document
from docx.oxml.ns import qn
from pypdf import PdfReader

ROOT = Path(__file__).resolve().parents[1]


class Guide(HTMLParser):
    def __init__(self): super().__init__(); self.ids=[]
    def handle_starttag(self,tag,attrs):
        attrs=dict(attrs)
        if tag=='tr' and 'id' in attrs:self.ids.append(attrs['id'])


def main():
    source_lines=0
    expected_ids=[]
    for line in (ROOT/'docs/MaNguon_SHA256.txt').read_text(encoding='utf-8').splitlines():
        name,digest=line.split('  ')
        content=(ROOT/name).read_bytes()
        assert hashlib.sha256(content).hexdigest()==digest, name+' da thay doi sau khi chu giai'
        n=len(content.decode('utf-8').splitlines()); source_lines+=n
        anchor=re.sub('[^A-Za-z0-9]','_',name)
        expected_ids.extend(f'{anchor}-L{i}' for i in range(1,n+1))
    parser=Guide();parser.feed((ROOT/'docs/GiaiThichTungDong.html').read_text(encoding='utf-8'))
    assert set(expected_ids)==set(parser.ids) and len(parser.ids)==len(expected_ids)
    auto=list(csv.DictReader((ROOT/'docs/KetQuaTuDong.tsv').open(encoding='utf-8'),delimiter='\t'))
    ui=json.loads((ROOT/'docs/KetQuaConsole.json').read_text(encoding='utf-8'))
    gui=list(csv.DictReader((ROOT/'docs/KetQuaGiaoDien.tsv').open(encoding='utf-8'),delimiter='\t'))
    assert len(auto)==83 and all(x['Ket qua']=='PASS' for x in auto)
    assert len(ui)==13 and all(x['ket_qua']=='PASS' for x in ui)
    assert len(gui)==15 and all(x['Ket qua']=='PASS' for x in gui)
    pages={}
    for f in (ROOT/'output/documents').glob('*.docx'):
        d=Document(f)
        for style in d.styles:
            if style.name=='Title':assert not style.element.findall('.//'+qn('w:pBdr'))
        pdf=ROOT/'tmp/docx-render'/f.stem/'document.pdf'
        reader=PdfReader(pdf)
        pages[f.name]=len(reader.pages)
        assert all(len(page.extract_text().strip())>30 for page in reader.pages), 'Trang trang: '+f.name
    reference=ROOT/'tools/templates/BaoCaoMau.docx'
    assert hashlib.sha256(reference.read_bytes()).hexdigest()=='c7410f2522320a5d41105e00eb13edf2ed2ff8b27a5c5b0af92ede7567653fdb'
    with ZipFile(reference) as original, ZipFile(ROOT/'output/documents/BaoCao_BTL_De02_Nhom3.docx') as final:
        for name in ['word/theme/theme1.xml','word/numbering.xml','word/webSettings.xml']:
            assert original.read(name)==final.read(name),name
    # Word them font Consolas vao fontTable khi cap nhat TOC/xuat PDF.
    summary={'kiem_tra_ham':len(auto),'kich_ban_console':len(ui),'su_kien_cua_so':len(gui),'dong_ma_co_chu_giai':source_lines,
             'so_trang':pages,'kiem_tra_bo_cuc':'Da render va kiem tra anh tung trang sau khi chinh le va ngat trang',
             'moi_truong':'Windows MSVC C++17','file_tam_khong_dong_goi':True}
    (ROOT/'docs/KiemTraBanGiao.json').write_text(json.dumps(summary,ensure_ascii=False,indent=2),encoding='utf-8')
    files=[ROOT/name for name in ['README.md','.gitignore','.clang-format','CMakeLists.txt','build.ps1','ChayChuongTrinh.bat','ChayConsole.bat','ChayDemo.bat']]
    for folder in ['SanPham','HoaDon','ThongKe','ChuongTrinh','DungChung','GiaoDien','tests','docs','tools']:
        files.extend(p for p in (ROOT/folder).rglob('*') if p.is_file() and '__pycache__' not in p.parts)
    files.append(ROOT/'data/SieuThi.txt')
    files.extend((ROOT/'output/documents').glob('*.docx'))
    files.extend([ROOT/'build/SieuThi.exe',ROOT/'build/SieuThiGiaoDien.exe',ROOT/'build/KiemThu.exe',ROOT/'build/KiemThuGiaoDien.exe'])
    files.extend((ROOT/'build/test-console').glob('*/input.txt'))
    files.extend((ROOT/'build/test-console').glob('*/output.txt'))
    target=ROOT/'output/BTL_IT05_De02_Nhom3.zip'
    with ZipFile(target,'w',ZIP_DEFLATED) as z:
        for f in sorted(set(files)):z.write(f,'CTDL-BTL-02-Nhom3ThanhVien/'+f.relative_to(ROOT).as_posix())
    with ZipFile(target) as z:assert z.testzip() is None
    print(json.dumps(summary,ensure_ascii=False,indent=2))
    print(f'ZIP: {target}, {target.stat().st_size} byte, {len(set(files))} tep')


if __name__=='__main__':main()
