"""Tao ba tai lieu Word tu mau, code va ket qua test thuc te. Can python-docx va Pillow."""
from pathlib import Path
from copy import deepcopy
from zipfile import ZipFile
import csv
import json
import hashlib
import re
import textwrap
from docx import Document
from docx.shared import Cm, Pt, RGBColor
from docx.enum.text import WD_ALIGN_PARAGRAPH
from docx.enum.table import WD_TABLE_ALIGNMENT, WD_CELL_VERTICAL_ALIGNMENT
from docx.oxml import OxmlElement
from docx.oxml.ns import qn
from PIL import Image, ImageDraw, ImageFont

ROOT = Path(__file__).resolve().parents[1]
OUT = ROOT/'output/documents'
OUT.mkdir(parents=True,exist_ok=True)
IMG = ROOT/'docs/images'
TEMPLATE = ROOT/'tools/templates/BaoCaoMau.docx'
AUTO = list(csv.DictReader((ROOT/'docs/KetQuaTuDong.tsv').open(encoding='utf-8'),delimiter='\t'))
UI = json.loads((ROOT/'docs/KetQuaConsole.json').read_text(encoding='utf-8'))
GUI = list(csv.DictReader((ROOT/'docs/KetQuaGiaoDien.tsv').open(encoding='utf-8'),delimiter='\t'))
TOTAL = len(AUTO) + len(UI)


def font(name='times.ttf',size=24): return ImageFont.truetype('C:/Windows/Fonts/'+name,size)


def console_image(name,title,lines):
    # Chi trich cac dong DA CHAY; khong tao cua so terminal gia.
    f = font('consola.ttf',22)
    width = max(950,max(int(f.getlength(x)) for x in lines)+65)
    im = Image.new('RGB',(width,90+len(lines)*32),(250,251,252))
    d = ImageDraw.Draw(im)
    d.text((26,18),title,font=font('arialbd.ttf',25),fill='#172b3c')
    for i,line in enumerate(lines): d.text((26,70+i*32),line,font=f,fill='#17212b')
    im.save(IMG/name)


def diagram(name,labels,nested=False):
    im = Image.new('RGB',(1300,260 if not nested else 390),'white')
    d = ImageDraw.Draw(im)
    f = font('arial.ttf',25)
    for i,label in enumerate(labels):
        x = 25+i*315
        d.rectangle((x,40,x+245,125),outline='#263b4f',width=3)
        d.multiline_text((x+15,54),label,font=f,fill='#17212b',spacing=4)
        if i < len(labels)-1:
            d.line((x+250,82,x+305,82),fill='#263b4f',width=3)
            d.polygon([(x+305,82),(x+291,74),(x+291,90)],fill='#263b4f')
    d.text((25,350 if nested else 170),'next luu dia chi node tiep theo; nullptr la ket thuc danh sach',font=f,fill='#263b4f')
    if nested:
        d.line((450,130,450,235),fill='#263b4f',width=3)
        d.polygon([(450,235),(442,220),(458,220)],fill='#263b4f')
        d.text((30,270),'HD01.chiTiet',font=f,fill='#263b4f')
        for i,label in enumerate(['SP01: 2 x 30000','SP02: 1 x 20000','nullptr']):
            x=260+i*330
            d.rectangle((x,250,x+290,320),outline='#263b4f',width=3)
            d.text((x+10,270),label,font=f,fill='#17212b')
            if i<2:
                d.line((x+292,284,x+323,284),fill='#263b4f',width=3)
                d.polygon([(x+323,284),(x+311,277),(x+311,291)],fill='#263b4f')
    im.save(IMG/name)


def flow_image():
    im=Image.new('RGB',(1400,850),'white'); d=ImageDraw.Draw(im); f=font('arial.ttf',32)
    def arrow(points):
        d.line(points,fill='#263b4f',width=3)
        x,y=points[-1]
        d.polygon([(x,y),(x-9,y-16),(x+9,y-16)],fill='#263b4f')
    for i,label in enumerate(['Nhap ban nhap hoa don','Kiem tra ma, ngay, chi tiet, tong tien',
                              'Tinh thu ton moi cho TAT CA san pham']):
        y=20+i*140
        d.rectangle((60,y,940,y+90),outline='#263b4f',width=3)
        d.text((500-d.textlength(label,font=f)/2,y+25),label,font=f,fill='#17212b')
        arrow([(500,y+95),(500,y+133)])
    d.polygon([(500,440),(980,500),(500,560),(20,500)],outline='#263b4f',width=3)
    label='Tat ca hop le va ton moi trong gioi han?'
    d.text((500-d.textlength(label,font=f)/2,479),label,font=f,fill='#17212b')
    arrow([(500,565),(500,650)])
    d.text((520,595),'Dung',font=f,fill='#17212b')
    d.rectangle((60,650,940,745),outline='#263b4f',width=3)
    label='Cap nhat kho va gan hoa don moi'
    d.text((500-d.textlength(label,font=f)/2,680),label,font=f,fill='#17212b')
    arrow([(985,500),(1190,500),(1190,700)])
    d.text((1020,455),'Sai',font=f,fill='#17212b')
    d.rectangle((995,705,1385,815),outline='#263b4f',width=3)
    d.multiline_text((1015,720),'Bao loi\nGiu nguyen du lieu',font=f,fill='#17212b',spacing=8)
    im.save(IMG/'luong_hoa_don.png')


def setup(doc,report=False):
    for name in ['Normal','Title','Subtitle','Heading 1','Heading 2','Heading 3']:
        if name not in doc.styles: doc.styles.add_style(name,1)
        style=doc.styles[name]
        style.font.name='Times New Roman'; style.font.color.rgb=RGBColor(0,0,0)
        style.font.size=Pt(14)
        rf=style.element.get_or_add_rPr().find(qn('w:rFonts'))
        if rf is not None:
            for attr in list(rf.attrib):
                if attr.split('}')[-1].lower().endswith('theme'):del rf.attrib[attr]
            for attr in ['ascii','hAnsi','eastAsia','cs']:rf.set(qn('w:'+attr),'Times New Roman')
        for border in list(style.element.findall('.//'+qn('w:pBdr'))):border.getparent().remove(border)
        for under in list(style.element.findall('.//'+qn('w:u'))):under.getparent().remove(under)
        style.paragraph_format.space_after=Pt(6)
        style.paragraph_format.line_spacing=1.08
        if name.startswith('Heading'):
            style.font.bold=True; style.paragraph_format.keep_with_next=True
            style.paragraph_format.space_before=Pt(10)
            outline=OxmlElement('w:outlineLvl'); outline.set(qn('w:val'),str(int(name[-1])-1)); style.element.get_or_add_pPr().append(outline)
        if name=='Title': style.font.size=Pt(18); style.font.bold=True
    for s in doc.sections:
        s.page_width=Cm(21); s.page_height=Cm(29.7)
        s.top_margin=Cm(2); s.bottom_margin=Cm(2)
        s.left_margin=Cm(3); s.right_margin=Cm(2)
    footer=doc.sections[0].footer.paragraphs[0]
    footer.alignment=WD_ALIGN_PARAGRAPH.CENTER
    field=OxmlElement('w:fldSimple'); field.set(qn('w:instr'),'PAGE'); footer._p.append(field)
    if 'Code' not in doc.styles:
        st=doc.styles.add_style('Code',1); st.font.name='Consolas'; st.font.size=Pt(9)
        st.paragraph_format.space_after=Pt(1); st.paragraph_format.line_spacing=1.0
    upd=OxmlElement('w:updateFields'); upd.set(qn('w:val'),'true'); doc.settings.element.append(upd)
    return doc


def p(doc,text='',bold=False):
    item=doc.add_paragraph()
    item.add_run(text).bold=bold
    return item


def h(doc,title,level=2): return doc.add_paragraph(title,style='Heading '+str(level))


def page(doc,title,level=2):
    # Bia va muc luc tach rieng; noi dung cac muc duoc chay lien tuc.
    if title in ['MỤC LỤC','1 XÁC ĐỊNH BÀI TOÁN']:
        doc.add_page_break()
    h(doc,title,level)


def table(doc,headers,rows,widths=None,padding=80):
    t=doc.add_table(rows=1,cols=len(headers)); t.alignment=WD_TABLE_ALIGNMENT.CENTER
    t.autofit=False
    if widths is None: widths=[16/len(headers)]*len(headers)
    for i,w in enumerate(widths): t.columns[i].width=Cm(w)
    for i,v in enumerate(headers):t.rows[0].cells[i].text=str(v)
    for row in rows:
        cells=t.add_row().cells
        for i,v in enumerate(row):cells[i].text=str(v)
    for ri,row in enumerate(t.rows):
        pr=row._tr.get_or_add_trPr()
        if ri==0:pr.append(OxmlElement('w:tblHeader'))
        pr.append(OxmlElement('w:cantSplit'))
        for ci,c in enumerate(row.cells):
            c.width=Cm(widths[ci]); c.vertical_alignment=WD_CELL_VERTICAL_ALIGNMENT.CENTER
            tcPr=c._tc.get_or_add_tcPr()
            borders=OxmlElement('w:tcBorders')
            for edge in ['top','left','bottom','right']:
                el=OxmlElement('w:'+edge); el.set(qn('w:val'),'single');el.set(qn('w:sz'),'4');el.set(qn('w:color'),'D9D9D9');borders.append(el)
            tcPr.append(borders)
            sh=OxmlElement('w:shd');sh.set(qn('w:fill'),'E8EDF2' if ri==0 else ('F6F8FA' if ri%2==0 else 'FFFFFF'));tcPr.append(sh)
            margins=OxmlElement('w:tcMar')
            for edge in ['top','left','bottom','right']:
                el=OxmlElement('w:'+edge);el.set(qn('w:w'),str(padding));el.set(qn('w:type'),'dxa');margins.append(el)
            tcPr.append(margins)
            for para in c.paragraphs:
                para.paragraph_format.space_after=Pt(2);para.paragraph_format.line_spacing=1.02
                para.alignment=WD_ALIGN_PARAGRAPH.CENTER if ci==0 and len(headers)>2 else WD_ALIGN_PARAGRAPH.LEFT
                for r in para.runs:r.font.size=Pt(11);r.font.name='Times New Roman';r.bold=ri==0
    p(doc)
    return t


def picture(doc,name,width=15.8,caption=''):
    item=doc.add_paragraph();item.alignment=WD_ALIGN_PARAGRAPH.CENTER
    item.add_run().add_picture(str(IMG/name),width=Cm(width))
    if caption:
        pp=p(doc,caption);pp.alignment=WD_ALIGN_PARAGRAPH.CENTER
        for r in pp.runs:r.italic=True;r.font.size=Pt(11)


def code(doc,lines):
    if isinstance(lines,str):lines=lines.splitlines()
    for line in lines:
        for part in textwrap.wrap(line,88,replace_whitespace=False,drop_whitespace=False) or ['']:
            doc.add_paragraph(part,style='Code')


def excerpt(doc,file,function,maxlines=18):
    lines=(ROOT/file).read_text(encoding='utf-8').splitlines()
    start=next(i for i,s in enumerate(lines) if re.search(r'\b'+function+r'\(',s))
    end=start; depth=0; begun=False
    while end<len(lines):
        depth+=lines[end].count('{')-lines[end].count('}')
        begun=begun or '{' in lines[end]
        end+=1
        if begun and depth==0:break
    end=min(end,start+maxlines)
    label=p(doc,f'{file} dòng {start+1} đến {end}',True)
    label.paragraph_format.keep_with_next=True
    code(doc,[f'{i+1:>3}  {lines[i]}' for i in range(start,end)])


def new_doc(title,intro):
    d=setup(Document());d.add_paragraph(title,style='Title');p(d,intro)
    return d


def report():
    d=Document(TEMPLATE)
    # Giu nguyen cac doan bia goc; thay dung cac o nhap thong tin.
    paragraphs=list(d.paragraphs)
    first_heading=next(x for x in paragraphs if x.text=='XÁC ĐỊNH BÀI TOÁN')
    body=d._element.body
    start=list(body).index(first_heading._p)
    for item in list(body)[start:]:
        if item.tag!=qn('w:sectPr'):body.remove(item)
    for para in d.paragraphs:
        for br in para._p.findall('.//'+qn('w:br')):
            if br.get(qn('w:type')) in ('page','column'):br.getparent().remove(br)
        if para.text=='<LOGO>':para.text=''
        elif para.text=='<HỌ VÀ TÊN – Lớp>':
            para.text='Nhóm 3 thành viên\nTV1  [Họ tên]  [Mã sinh viên]\nTV2  [Họ tên]  [Mã sinh viên]\nTV3  [Họ tên]  [Mã sinh viên]'
            for r in para.runs:r.font.size=Pt(14);r.bold=True
        elif para.text.startswith('(Danh sách các thành viên'):
            para.text='Lớp  [Tên lớp]'
        elif para.text=='<TÊN ĐỀ TÀI>':
            para.text='QUẢN LÝ BÁN HÀNG SIÊU THỊ'
            for r in para.runs:r.font.size=Pt(20);r.bold=True
        elif para.text=='MÔN: CẤU TRÚC DỮ LIỆU':para.text='MÔN CẤU TRÚC DỮ LIỆU VÀ GIẢI THUẬT'
        elif para.text.startswith('Giảng viên hướng dẫn:'):para.text='Giảng viên hướng dẫn  [Họ tên giảng viên]'
        elif para.text.startswith('Hà Nội –'):para.text='Hà Nội 2026'
    # Bu do dai 4 dong thanh vien bang cach bo 3 doan trong tren bia.
    removed=0
    for para in list(d.paragraphs):
        if not para.text.strip() and removed<3:
            para._p.getparent().remove(para._p);removed+=1
    setup(d,True)
    page(d,'MỤC LỤC',level=2)
    toc=d.add_paragraph();fld=OxmlElement('w:fldSimple');fld.set(qn('w:instr'),'TOC \\o "1-1" \\h \\z \\u');toc._p.append(fld)
    h(d,'Phân công nội dung báo cáo')
    table(d,['Người','Code và nội dung phụ trách'],[
        ['TV1','SanPham. Phần 1; cấu trúc sản phẩm; tìm, sắp xếp; cài đặt và test sản phẩm.'],
        ['TV2','HoaDon. Cấu trúc hóa đơn, chi tiết; tiền, kho; cài đặt và test hóa đơn.'],
        ['TV3','ThongKe và ChuongTrinh. Thống kê, menu, file, kiểm thử tích hợp; tổng hợp báo cáo và kết luận.']], [2,14])
    p(d,'Cả nhóm thống nhất giao diện hàm, cùng đọc DungChung và đối chiếu bản giải thích từng dòng trước khi bảo vệ. Danh sách họ tên trên bìa cần được điền và sắp theo quy tắc của lớp.')

    page(d,'1 XÁC ĐỊNH BÀI TOÁN',1)
    p(d,'Đề tài xây dựng chương trình C++ quản lý bán hàng siêu thị theo chủ đề 02 của học phần IT05. Giao diện cửa sổ Windows dùng để thao tác và demo; bản console dùng cùng nghiệp vụ. Chương trình quản lý sản phẩm và hóa đơn; mỗi hóa đơn có danh sách chi tiết sản phẩm được bán.')
    p(d,'Người dùng có thể nhập, xem, thêm, sửa, xóa, tìm và sắp xếp sản phẩm; lập, sửa, hủy hóa đơn; xem doanh thu và hàng tồn. Danh sách liên kết đơn được tự cài đặt cho cả ba loại danh sách.')
    table(d,['Tiêu chí đề bài','Cài đặt','Điểm'],[
        ['Nhập in và đọc lưu','Hai nghiệp vụ và bản lưu chung','2'],['Thêm sửa xóa','Sản phẩm và hóa đơn','1,5'],
        ['Tìm kiếm ít nhất 2','Mã SP, tên SP, mã HD, ngày HD','0,5'],['Sắp xếp ít nhất 4','Mã, tên, giá, tồn sản phẩm','2'],
        ['Lớn nhất nhỏ nhất ít nhất 4','Giá SP cao/thấp, tổng HD lớn/nhỏ','1'],['Tổng TB đếm ít nhất 5','Doanh thu, tồn, TB, số SP, số HD','1'],
        ['Thống kê điều kiện ít nhất 5','Tồn thấp, hết hàng, giá, tiền HD, ngày','1'],['Chương trình chính','Menu và demo gọi lần lượt chức năng','1']], [6.0,8.8,1.2])
    p(d,'Phạm vi: một người dùng, một tiến trình, giá tiền đồng nguyên; chưa có thuế, khuyến mãi, khách hàng, công nợ hoặc chức năng nhập hàng riêng. Xóa hóa đơn được hiểu là hủy giao dịch và hoàn hàng.')

    page(d,'2 XÁC ĐỊNH CTDL BIỂU DIỄN BÀI TOÁN',1)
    h(d,'2.1 Sản phẩm và danh sách liên kết đơn')
    p(d,'Một struct là mẫu bản ghi gồm nhiều trường. Node chứa bản ghi và con trỏ next. Con trỏ là biến giữ địa chỉ của một vùng nhớ. Danh sách chỉ giữ head để biết node đầu; nullptr biểu thị không còn node.')
    picture(d,'danh_sach.png',caption='Hình 1 Danh sách sản phẩm do chương trình tự quản lý')
    table(d,['Trường','Kiểu','Ý nghĩa'],[
        ['ma','string','Mã duy nhất, ví dụ SP01'],['ten','string','Tên mặt hàng'],['loai','string','Nhóm hàng'],
        ['donVi','string','Hộp, gói, chai hoặc kg'],['donGia','long long','Đơn giá đồng hiện tại'],['tonKho','int','Số lượng đang có trong kho']], [3,3,10])
    code(d,'struct NodeSanPham\n{\n    SanPham data;\n    NodeSanPham* next = nullptr;\n};\n\nstruct DanhSachSanPham\n{\n    NodeSanPham* head = nullptr;\n};')
    p(d,'Dữ liệu thực tế nằm trong các node được tạo bằng new. Không dùng container thư viện để thay danh sách cần học. Mảng dữ liệu mẫu trong demo chỉ là đầu vào để tạo các node.')

    page(d,'2.2 Hóa đơn và chi tiết hóa đơn')
    picture(d,'hoa_don.png',caption='Hình 2 Mỗi hóa đơn có một danh sách chi tiết riêng')
    table(d,['Bản ghi','Các trường','Cách dùng'],[
        ['HoaDon','ma, ngay, chiTiet, tongTien','Mã duy nhất; ngày hợp lệ; chiTiet là đầu danh sách dòng hàng.'],
        ['ChiTietHoaDon','maSP, tenSP, donGia, soLuong','Lưu mã cùng tên và giá tại thời điểm bán.'],
        ['NodeHoaDon','data, next','Nối các hóa đơn thành danh sách đơn.'],
        ['NodeChiTiet','data, next','Nối các dòng trong một hóa đơn.']], [3.3,5.1,7.6])
    p(d,'Thành tiền một dòng = số lượng × đơn giá. Tổng tiền hóa đơn = tổng thành tiền các dòng. Thành tiền được tính từ hai trường, không lưu thêm bản sao. Tổng hóa đơn có lưu để dễ in và thống kê, đồng thời được kiểm tra lại trước khi ghi nhận hoặc đọc file.')
    p(d,'Chi tiết lưu tên và giá cũ nên việc sửa tên hoặc giá sản phẩm không làm đổi lịch sử bán hàng. Mã sản phẩm đang được hóa đơn tham chiếu không được đổi hoặc xóa. Hủy hóa đơn cuối cùng tham chiếu một sản phẩm sẽ cho phép xóa sản phẩm đó.')
    p(d,'Tổng bộ nhớ O(n + h + d), với n là số sản phẩm, h là số hóa đơn và d là tổng số chi tiết. Cuối chương trình phải xóa các node chi tiết, hóa đơn và sản phẩm.')

    page(d,'2.3 Dữ liệu đầu vào và đầu ra')
    table(d,['Chức năng','Input','Output'],[
        ['Thêm SP','Mã, tên, loại, đơn vị, giá, tồn','Danh sách có thêm node hoặc lý do từ chối'],
        ['Thêm HD','Mã, ngày, từng mã SP và lượng','Hóa đơn mới, tổng tiền, tồn được giảm'],
        ['Sửa HD','Mã cũ và nội dung thay thế','Kho đổi theo chênh lệch hoặc giữ nguyên nếu lỗi'],
        ['Tìm và sắp','Từ khóa hoặc tiêu chí và chiều','Các kết quả hoặc danh sách đã sắp'],
        ['Thống kê','Ngưỡng, đoạn giá hoặc ngày','Danh sách phù hợp, tổng, trung bình, số đếm'],
        ['Đọc lưu','Đường dẫn bản lưu','Hai danh sách và chi tiết được nạp/ghi đồng bộ']], [3,6,7])
    p(d,'Giới hạn: 1.000 sản phẩm, 1.000 hóa đơn, 1.000 dòng mỗi hóa đơn; tồn và lượng bán tối đa 1.000.000; giá tối đa 1.000.000.000 đồng; tổng một hóa đơn tối đa 10^15 đồng. Tổng doanh thu tối đa 10^18 đồng, nằm trong miền long long.')
    p(d,'Mã dài 1 đến 20 ký tự A-Z, 0-9, gạch dưới hoặc gạch nối. Tên tối đa 80 byte UTF-8; loại 40 byte; đơn vị 20 byte. Chuỗi không được rỗng, toàn dấu cách hoặc có ký tự điều khiển. Giá phải dương; tồn được bằng 0.')
    p(d,'Ngày có dạng dd/mm/yyyy, năm 1900 đến 9999; kiểm tra số ngày của tháng và năm nhuận. Khoảng ngày và giá lấy cả hai đầu. Điều kiện dưới ngưỡng dùng <; trên ngưỡng dùng >.')

    page(d,'3 XÁC ĐỊNH CÁC THUẬT TOÁN',1)
    h(d,'3.1 Tìm kiếm thêm xóa và sắp xếp')
    p(d,'Tìm tuần tự: bắt đầu p = head, so mã, nếu chưa đúng thì p = p->next; gặp mã cần tìm trả p, hết danh sách trả nullptr. Tìm theo tên duyệt tương tự nhưng kiểm tra từ khóa có nằm trong tên và in mọi kết quả.')
    p(d,'Thêm cuối: kiểm tra dữ liệu, trùng mã và giới hạn; tạo node; nếu rỗng đặt head, ngược lại tìm node cuối và nối next. Xóa: nhớ node trước, bỏ liên kết tới node cần xóa rồi delete. Trường hợp xóa đầu phải cập nhật head.')
    h(d,'Selection Sort cho bốn tiêu chí')
    p(d,'Tại mỗi vị trí p, đặt chon = p. Duyệt q từ p->next đến cuối, cập nhật chon khi gặp giá trị tốt hơn. Đổi data của p và chon rồi chuyển p sang node sau. Tăng thì chọn nhỏ hơn; giảm thì chọn lớn hơn. Giá trị bằng nhau được so tiếp theo mã.')
    table(d,['Lượt','Đoạn giá','Kết quả'],[['Ban đầu','30000, 10000, 20000','Chưa có phần được sắp'],['1','Chọn 10000','10000, 30000, 20000'],['2','Chọn 20000','10000, 20000, 30000']], [2,6,8])
    p(d,'Tìm và thêm cuối O(n); sắp xếp O(n²), bộ nhớ phụ O(1). So sánh mã/tên còn phụ thuộc độ dài chuỗi nhưng đã có giới hạn ngắn. Selection Sort được chọn vì dễ hiểu với danh sách nhỏ; không gọi std::sort.')

    page(d,'3.2 Ghi nhận hóa đơn và kiểm tra tồn kho')
    picture(d,'luong_hoa_don.png',width=14,caption='Hình 3 Luồng xử lý hóa đơn trước khi thay đổi dữ liệu')
    p(d,'Tồn mới = tồn hiện tại + lượng cũ - lượng mới. Khi thêm, lượng cũ bằng 0; khi xóa, lượng mới bằng 0. Kiểm tra toàn bộ trước khi cập nhật để một dòng hết hàng không làm trừ kho các dòng còn lại.')
    p(d,'Ví dụ kho 8, bán 3 còn 5; sửa thành 6 thì 5 + 3 - 6 = 2. Sửa tiếp thành 9 cho kết quả -1 nên từ chối, kho vẫn 2. Xóa hóa đơn bán 6 thì kho trở lại 8. Hoàn kho vượt giới hạn cũng bị từ chối toàn bộ.')
    p(d,'Sửa là nhập lại toàn bộ nội dung. Dòng giữ nguyên mã sản phẩm dùng tên và giá bán cũ; dòng mới dùng giá hiện tại. Nếu sai, cửa sổ giữ nháp để sửa, console bỏ nháp. Khi hủy thì giải phóng; thành công danh sách hóa đơn nhận quyền sở hữu các node chi tiết.')

    page(d,'3.3 Thống kê ngày và đọc lưu file')
    p(d,'Tổng và đếm: duyệt từng node, cộng tiền hoặc tồn, tăng bộ đếm. Trung bình = tổng tiền / số hóa đơn, ép sang double trước khi chia; danh sách rỗng trả 0. Cực trị: lấy node đầu làm mốc, duyệt tìm giá trị cực trị, duyệt lại để in mọi trường hợp đồng hạng.')
    p(d,'Năm thống kê điều kiện dùng cùng cách duyệt: tồn < ngưỡng; tồn = 0; giá thuộc đoạn; tổng hóa đơn > ngưỡng; ngày bán thuộc đoạn. Đổi ngày thành số yyyymmdd để so sánh theo thời gian. Kiểm tra ngày và thứ tự hai đầu đoạn trước khi duyệt.')
    h(d,'Lưu đồng bộ trong một file văn bản')
    p(d,'Một file chứa các khối SIEUTHI 1, SANPHAM, HOADON cùng chi tiết và END. Gộp file thay cho gợi ý ba file trong kế hoạch để tránh lưu kho và hóa đơn lệch nhau. std::quoted hỗ trợ chuỗi có khoảng trắng và dấu nháy.')
    p(d,'Đọc vào danh sách tạm; chỉ thay dữ liệu hiện tại sau khi mọi bản ghi, mã tham chiếu, tổng tiền và dấu kết thúc đều hợp lệ. Không gọi thao tác bán hàng khi nạp vì tồn trong file đã là tồn sau bán.')
    p(d,'Lưu vào file .tmp, đóng và kiểm tra lỗi, sau đó thay file chính. Thất bại thì báo lỗi và giữ file cũ. Chương trình chưa xử lý nhiều tiến trình cùng ghi hoặc cam kết phục hồi mọi tình huống mất điện.')
    p(d,'Độ phức tạp: tổng, cực trị và lọc O(n) hoặc O(h). Ghi nhận hóa đơn dùng tìm tuần tự nên có thể O(h + k² + nk), với k dòng chi tiết. Quy mô giới hạn giữ cách cài đặt này dễ hiểu và đủ dùng cho bài tập.')

    page(d,'4 LẬP TRÌNH CÀI ĐẶT',1)
    table(d,['Thư mục','Tệp chính','Người'],[
        ['SanPham','SanPham.h, SanPham.cpp, TestSanPham.cpp','TV1'],['HoaDon','HoaDon.h, HoaDon.cpp, TestHoaDon.cpp','TV2'],
        ['ThongKe','ThongKe.h, ThongKe.cpp, TestThongKe.cpp','TV3'],['ChuongTrinh','main.cpp, LuuTru.h/.cpp, Demo.h/.cpp, TestLuuTru.cpp','TV3'],
        ['DungChung','TienIch.h, TienIch.cpp','Cả nhóm'],['tests','Test.h, TestMain.cpp','TV3 tích hợp']], [3.4,10.6,2])
    p(d,'Mỗi nghiệp vụ có HuongDan.md và test riêng. TV1 sở hữu docSanPham/ghiSanPham; TV2 sở hữu docHoaDon/ghiHoaDon. TV3 mở và ghép file chung, gọi các hàm đó. .h công bố giao diện, .cpp thực hiện; main chỉ điều phối.')
    h(d,'Biên dịch và chạy từ thư mục gốc')
    code(d,'.\\build.ps1 -Test\n.\\build\\SieuThi.exe\n.\\build\\SieuThi.exe --demo')
    p(d,'Script chọn g++ C++17 nếu có, nếu không tìm bộ Visual Studio C++. Bản kiểm tra bàn giao dùng MSVC trên Windows và không xuất hiện cảnh báo biên dịch trong log. Có CMakeLists.txt để mở dự án bằng IDE hỗ trợ CMake.')
    p(d,'Menu chính gọi menu sản phẩm, hóa đơn và thống kê; hỗ trợ lưu, đọc lại file, demo và lưu khi thoát. Nhập số dùng getline rồi phân tích cả dòng nên không mắc lỗi bỏ sót dòng hoặc nhận 12abc thành 12.')

    page(d,'4.2 Một số đoạn cài đặt chính')
    excerpt(d,'SanPham/SanPham.cpp','timSanPham',40)
    p(d,'p bắt đầu ở node đầu. Điều kiện p kiểm tra còn node. p->data.ma lấy mã trong node; bằng mã cần tìm thì trả địa chỉ p. Không gặp mã nào thì trả nullptr.')
    excerpt(d,'HoaDon/HoaDon.cpp','kiemTraKho',40)
    p(d,'soLuongCu là lượng đã bán trước khi sửa; soLuongMoi là lượng muốn bán sau khi sửa. Hàm soLuongTrongHoaDon trả 0 nếu không có dòng hàng. Vòng lặp chỉ tính thử; capNhatKho được gọi sau khi kiểm tra hết. Bản chú giải docs/GiaiThichTungDong.html giải thích toàn bộ mã .h/.cpp, gồm cả phần cửa sổ, theo số dòng.')

    page(d,'5 KIỂM THỬ LẬP BỘ TEST',1)
    h(d,'5.1 Dữ liệu mẫu và kết quả mong đợi')
    table(d,['Mã','Giá','Tồn hiện tại'],[['SP01',30000,8],['SP02',20000,4],['SP03',25000,20],['SP04',10000,0],['SP05',60000,3],['SP06',10000,10]],[4,6,6])
    p(d,'HD01 ngày 01/11/2026: SP01 × 2 và SP02 × 1, tổng 80000. HD02 ngày 02/11/2026: SP05 × 1, tổng 60000. HD03 cùng ngày: SP04 × 1, tổng 10000. Các lượng tồn trên đã là tồn sau ba giao dịch.')
    picture(d,'tong_hop.png',width=15,caption='Hình 4 Kết quả chạy thực tế trích từ bản ghi console UI01')
    p(d,'Doanh thu 150000; tổng tồn 45; trung bình 50000; 6 mã sản phẩm; 3 hóa đơn. Doanh thu riêng ngày 02/11/2026 là 70000. Các giá trị được tính độc lập bằng tay để làm mốc đối chiếu.')

    page(d,'5.2 Kết quả kiểm thử tự động')
    p(d,f'Đã chạy {len(AUTO)} kiểm tra hàm và {len(UI)} kịch bản console, tổng cộng {TOTAL} kết quả PASS, không có FAIL. Các test sản phẩm, hóa đơn, thống kê và file chạy trên dữ liệu riêng; bộ test console cũng không sửa data/SieuThi.txt.')
    table(d,['Nhóm','Nội dung được kiểm tra'],[
        ['Sản phẩm','CRUD, mã trùng, tên, 4 tiêu chí tăng/giảm, bảo vệ mã đã bán, giới hạn.'],
        ['Hóa đơn','Hết hàng, nhiều dòng, sửa tăng/giảm/đổi SP, hủy hoàn kho, giữ giá cũ.'],
        ['Thống kê','Kết quả mẫu, rỗng, đồng hạng, biên ngưỡng, ngày và khoảng đảo ngược.'],
        ['File','Round trip toàn bộ dữ liệu, ghi đè, file thiếu/sai, tổng sai, giữ dữ liệu cũ.'],
        ['Console','Nhập sai, menu CRUD, EOF giữa hóa đơn, file hỏng, demo và tham số.']], [3,13])
    picture(d,'test.png',width=15.5,caption='Hình 5 Kết quả thực tế trích từ bộ test hàm và bộ test console')
    p(d,'Chi tiết từng ca, Input/Output và lệnh chạy có trong HuongDanChayVaKiemThu.docx. Bản ghi kiểm chứng: docs/KetQuaTuDong.tsv, KetQuaConsole.json, KetQuaBienDichVaTest.txt và KetQuaDemo.txt.').alignment=WD_ALIGN_PARAGRAPH.LEFT

    page(d,'5.3 Các ca tích hợp tiêu biểu')
    table(d,['Ca','Thao tác và đầu vào','Kết quả đã kiểm tra'],[
        ['HD03','Thêm HD04 bán SP01 × 3','Kho SP01 từ 8 xuống 5; nháp bàn giao chi tiết.'],
        ['HD08','Sửa HD04 từ 3 lên 6','Kho 5 + 3 - 6 = 2.'],['HD09','Sửa tiếp từ 6 lên 9','Từ chối; kho vẫn 2 và HD vẫn bán 6.'],
        ['HD10','Giá mới 99000, sửa HD04 còn 2','Vẫn dùng giá cũ 30000; kho trở thành 6.'],
        ['HD05','Dòng 1 SP02 còn hàng, dòng 2 SP04 hết','Từ chối toàn bộ, cả kho và hóa đơn giữ nguyên.'],
        ['FILE02','Lưu rồi đọc bản lưu','Mọi trường khớp, không trừ kho thêm.'],['UI07','Hết đầu vào sau dòng 1 của bản nháp','Bỏ HD04 đang nhập; giữ ba hóa đơn hoàn thành.'],
        ['UI08','Khởi động bằng file sai tiêu đề','Dừng và giữ nguyên file hỏng.']], [1.8,6.5,7.7])
    p(d,'Với thao tác thất bại, bộ test chụp toàn bộ sản phẩm, hóa đơn, chi tiết trước và sau để so sánh. Vì vậy việc báo lỗi đúng nhưng lỡ sửa một phần kho vẫn làm ca test thất bại.')
    p(d,'Test xác nhận các trường hợp đã chạy trong môi trường bàn giao. Chưa kiểm tra tính chịu tải nhiều người dùng hoặc mọi sự cố phần cứng. Chương trình phục vụ một người dùng, mỗi file chỉ được một tiến trình mở để ghi.')

    page(d,'6 TỐI ƯU HÓA CHƯƠNG TRÌNH',1)
    p(d,'Code được tổ chức thành hàm theo nghiệp vụ, dùng lại hàm tìm, đếm và kiểm tra thay vì chép cùng một đoạn vào nhiều menu. Thành tiền được tính khi cần để không có thêm trường dữ liệu dễ lệch. Các hàm thống kê chỉ duyệt danh sách, không sắp xếp để tìm cực trị.')
    p(d,'Danh sách liên kết dùng đúng new/delete và tách dọn bộ nhớ khỏi hủy giao dịch. Nháp hóa đơn giúp kiểm tra trước khi thay dữ liệu, tránh phải hoàn tác nhiều bước. Giá trị tiền nguyên và các giới hạn giúp tránh sai số và tràn số trong phạm vi bài tập.')
    p(d,'Selection Sort có O(n²) nhưng dễ hiểu, không cần mảng phụ và đủ cho quy mô giới hạn. Nếu dữ liệu lớn, có thể thay bằng Merge Sort trên danh sách hoặc thêm bảng tra mã; các lựa chọn đó chưa được đưa vào để giữ cách cài đặt ở mức cơ bản.')
    h(d,'Kết luận và hướng phát triển')
    p(d,'Chương trình đã thể hiện danh sách liên kết đơn cho hai đối tượng chính và danh sách chi tiết lồng trong hóa đơn. Các nhóm nhập xuất, CRUD, tìm kiếm, sắp xếp, cực trị, tổng trung bình đếm và thống kê điều kiện đều có chức năng gọi được từ menu và demo.')
    p(d,'Hướng phát triển: tách nghiệp vụ nhập hàng/kiểm kê, bổ sung khách hàng và khuyến mãi, hỗ trợ sắp xếp tiếng Việt theo từ điển, cơ sở dữ liệu và phân quyền. Khi mở rộng cần giữ nguyên nguyên tắc kiểm tra toàn bộ hóa đơn trước khi cập nhật kho.')

    giao_dien(d, 'report')
    page(d,'TÀI LIỆU THAM KHẢO',1)
    p(d,'1. Trường Đại học Mở Hà Nội. Tệp 2021.05-CTDL-Đề BTL.pdf trong bộ tài liệu IT05. Sử dụng trang chủ đề 02 để xác định đối tượng, cấu trúc dữ liệu, nhóm chức năng và yêu cầu báo cáo.')
    p(d,'2. Trường Đại học Mở Hà Nội. Tệp 2021.05-CTDL-Báo cáo mẫu.doc. Sử dụng trang bìa, khổ giấy, lề và bố cục sáu phần làm mẫu báo cáo.')
    p(d,'3. Tài liệu Phan_cong_BTL_IT05_Nhom_3_thanh_vien.pdf do nhóm cung cấp. Sử dụng phân chia nghiệp vụ, các yêu cầu thống kê và quy ước phối hợp.')
    p(d,'4. Mã nguồn và kết quả chạy của dự án BTL_IT05. Các tệp SanPham, HoaDon, ThongKe, ChuongTrinh, DungChung và các bản ghi kiểm thử kèm theo bài nộp.')
    h(d,'Tệp kèm theo phục vụ học và bảo vệ')
    p(d,'DacTaVaPhanCong.docx hướng dẫn giao diện hàm, trách nhiệm và cách giải thích của từng người. HuongDanChayVaKiemThu.docx hướng dẫn chạy và đối chiếu Input/Output. docs/GiaiThichTungDong.html cho phép lọc nghiệp vụ và đọc từng dòng mã cùng lời giải thích ngắn.')
    p(d,'Các thuật ngữ và công thức trong báo cáo mô tả trực tiếp cách chương trình đang cài đặt. Nhóm cần điền thông tin cá nhân, rà lại bản phân công theo tên thực tế và tập chạy chương trình trước khi nộp.')
    d.save(OUT/'BaoCao_BTL_De02_Nhom3.docx')


def specification():
    d=new_doc('Đặc tả và phân công bài tập lớn đề 02','Tài liệu dành cho ba thành viên, kể cả người mới đọc C++. Mỗi người đọc từ vựng chung, phần nghiệp vụ của mình và bản giải thích từng dòng trước khi chạy thử và bảo vệ.')
    table(d,['Người','Phần sở hữu','Lệnh tập kiểm tra'],[
        ['TV1','SanPham','build/KiemThu.exe SanPham'],['TV2','HoaDon','build/KiemThu.exe HoaDon'],
        ['TV3','ThongKe và ChuongTrinh','build/KiemThu.exe ThongKe hoặc LuuTru']], [1.7,6.1,8.2])
    h(d,'Từ vựng dùng xuyên suốt')
    table(d,['Từ trong code','Hiểu bằng lời'],[
        ['struct','Mẫu phiếu ghi nhiều thông tin về một đối tượng.'],['node','Hộp chứa một bản ghi và địa chỉ hộp tiếp theo.'],
        ['con trỏ *','Biến giữ địa chỉ; NodeSanPham* p là địa chỉ một node sản phẩm.'],['head và next','Địa chỉ node đầu và địa chỉ node tiếp theo.'],
        ['nullptr','Không có địa chỉ node; danh sách rỗng hoặc đã đi đến cuối.'],['p->data','Đi theo địa chỉ p rồi lấy bản ghi trong node.'],
        ['new và delete','Xin bộ nhớ cho node và trả lại khi không còn cần.'],['tham chiếu &','Dùng biến gốc của nơi gọi; thay đổi có thể ảnh hưởng dữ liệu gốc.'],
        ['.h và .cpp','File công bố cách gọi và file thực hiện các bước.']], [4,12])

    page(d,'TV1 Đặc tả quản lý sản phẩm')
    p(d,'Dữ liệu: ma, ten, loai, donVi, donGia, tonKho. Giá dùng long long; tồn dùng int. Danh sách được biểu diễn bằng head của NodeSanPham. Đọc SanPham.h để biết các trường, rồi SanPham.cpp để theo dõi từng thao tác.')
    table(d,['Hàm','Đầu vào và kết quả cần hiểu'],[
        ['timSanPham','Nhận danh sách và mã; trả node hoặc nullptr. Không sửa dữ liệu.'],['themSanPham','Nhận bản ghi hợp lệ; kiểm tra trùng mã; nối node cuối. Trả bool và lỗi.'],
        ['suaSanPham','Nhận mã cũ và bản mới; chặn đổi mã có hóa đơn, chặn mã mới trùng.'],['xoaSanPham','Nhận mã; chặn sản phẩm đã bán; nối lại liên kết rồi delete.'],
        ['timTheoTen','In mọi tên chứa từ khóa; trả số kết quả. Hoa thường ASCII được coi như nhau.'],
        ['sapXepSanPham','Tiêu chí 1 mã, 2 tên, 3 giá, 4 tồn; cờ tang chọn tăng/giảm.'],['giaiPhongSanPham','Xóa lần lượt các node; khi xong head phải bằng nullptr.'],
        ['docSanPham và ghiSanPham','TV1 đọc/ghi khối SANPHAM qua luồng file do TV3 mở; đọc vào danh sách tạm.']], [4,12])
    p(d,'Luồng thêm: nhập bản ghi → kiểm tra → tìm trùng mã → tạo node → tìm cuối → nối node. Luồng xóa: tìm p và truoc → kiểm tra liên kết hóa đơn → đổi head hoặc truoc->next → delete p.')
    p(d,'Khi thi: tự vẽ ba node, giải thích head, next; chạy thêm/sửa/xóa SP07; chạy tìm mã/tên; trình bày bốn tiêu chí sắp xếp. Bộ test sở hữu đặt ở SanPham/TestSanPham.cpp.')

    page(d,'TV1 Đọc thuật toán theo từng dòng')
    excerpt(d,'SanPham/SanPham.cpp','timSanPham',40)
    p(d,'Dòng khai báo nhận ds và ma. Vòng for tạo p ở đầu danh sách, chỉ chạy khi p khác nullptr, sau mỗi lượt chuyển sang next. Dòng if so mã bản ghi; đúng thì return p. Return nullptr cuối hàm có nghĩa là không tìm thấy, không phải lỗi máy.')
    p(d,'Selection Sort: p là vị trí đang xếp, chon là node tốt nhất tìm được, q duyệt các node phía sau. Mỗi lượt so theo tiêu chí, rồi đổi hai biến data bằng swap. Next không đổi. Ví dụ [30000,10000,20000] sau hai lượt thành [10000,20000,30000].')
    p(d,'Mã đã bán không được xóa/đổi vì hóa đơn còn cần tra nó. Sửa tên hoặc giá hiện tại vẫn được phép; tên và giá cũ trong hóa đơn là bản chụp riêng. Sau khi sắp xếp, cần tìm lại sản phẩm bằng mã vì data ở node có thể đã đổi.')
    p(d,'Bản đầy đủ: mở docs/GiaiThichTungDong.html, chọn SanPham; đọc SanPham.h trước rồi SanPham.cpp. Bấm số dòng để có mốc đối chiếu chính xác trong trình soạn thảo. Đọc thêm TestSanPham.cpp để hiểu từng dữ liệu sai được thử.')

    page(d,'TV2 Đặc tả hóa đơn và tồn kho')
    p(d,'Hóa đơn gồm mã, ngày, con trỏ chiTiet và tổng tiền. Chi tiết gồm mã sản phẩm, tên lúc bán, giá lúc bán, lượng bán. Mỗi hóa đơn có danh sách chi tiết riêng, không dùng chung node với sản phẩm.')
    table(d,['Hàm hoặc bước','Hợp đồng phải giữ'],[
        ['themDong','Chỉ tạo dòng trong nháp, chưa trừ kho. Không có mã SP, lượng sai hoặc trùng dòng thì từ chối.'],
        ['hoaDonHopLe','Kiểm tra mã, ngày, ít nhất một dòng, sản phẩm tồn tại, tổng đúng và trong giới hạn.'],
        ['kiemTraKho','Tính thử cho tất cả sản phẩm; thất bại không sửa bất cứ node nào.'],
        ['capNhatKho','Chỉ chạy sau khi kiểm tra thành công, áp dụng cùng công thức đã tính thử.'],
        ['themHoaDon','Chặn mã HD trùng, nhận chi tiết từ nháp, trừ kho.'],['suaHoaDon','Thay toàn bộ nội dung; giữ giá/tên cũ ở dòng SP vẫn tồn tại.'],
        ['xoaHoaDon','Hoàn đủ lượng cũ trước khi gỡ node và dọn chi tiết.'],
        ['docHoaDon và ghiHoaDon','TV2 đọc/ghi hóa đơn kèm chi tiết qua luồng file; đọc không trừ kho.']], [4,12])
    p(d,'Ví dụ độc lập: kho 8; bán 3 còn 5; sửa thành 6 còn 2; sửa thành 9 bị từ chối, kho vẫn 2; xóa hóa đơn bán 6 thì trở lại 8. Nếu đổi từ SP01 sang SP02 phải hoàn SP01 và trừ SP02 trong cùng thao tác.')
    p(d,'Đọc dữ liệu từ file không phải một lần bán mới, vì vậy không được gọi themHoaDon để nạp lại. TV2 cần giải thích điều này khi trao đổi với TV3 về lưu trữ.')

    page(d,'TV2 Bản nháp và cách đọc con trỏ')
    excerpt(d,'HoaDon/HoaDon.cpp','kiemTraKho',40)
    p(d,'soLuongCu và soLuongMoi có tên đúng với ý nghĩa: lượng trước và sau khi sửa. Hàm nhỏ soLuongTrongHoaDon tìm một dòng và trả lượng; không có hóa đơn hoặc không có dòng thì trả 0. Ví dụ tồn 5, lượng cũ 3, lượng mới 6 thì tồn mới = 5 + 3 - 6 = 2.')
    p(d,'Quyền sở hữu: nháp tạo các node chi tiết. Thành công thì node hóa đơn nhận chúng, đặt nhap.chiTiet = nullptr. Nếu sai, cửa sổ giữ nháp để sửa, console bỏ nháp. Hủy nháp thì giải phóng. giaiPhongHoaDon dọn bộ nhớ khi thoát; xoaHoaDon hủy giao dịch có hoàn kho.')
    p(d,'Khi thi: vẽ HD01 có hai dòng; tính tiền tay; chạy thêm, sửa tăng, sửa giảm, thử thiếu hàng ở dòng thứ hai và xóa. Giải thích vì sao chưa trừ kho trong themDong và vì sao hai bản HoaDon không được tùy ý cùng sở hữu một con trỏ chiTiet.')
    p(d,'Bản đầy đủ: lọc HoaDon trong docs/GiaiThichTungDong.html. Test nằm trong HoaDon/TestHoaDon.cpp. Các ca HD03, HD05, HD08 đến HD12 là chuỗi quan trọng nhất để tập giải thích tiền và kho.')

    page(d,'TV3 Đặc tả thống kê')
    table(d,['Hàm hoặc nhóm','Input và Output'],[
        ['sanPhamGiaCucTri','Danh sách SP, cờ lớn/nhỏ; in tất cả sản phẩm đồng giá cực trị.'],
        ['hoaDonCucTri','Danh sách HD, cờ lớn/nhỏ; in mọi hóa đơn đồng tổng cực trị.'],
        ['tongDoanhThu và tongTonKho','Duyệt và cộng; trả long long.'],['trungBinhHoaDon','Tổng chia số HD dạng double; danh sách rỗng trả 0.'],
        ['demSanPham và demHoaDon','Gọi lại hàm trong module chủ quản; đếm node.'],['tonDuoiNguong và hetHang','Lọc < ngưỡng; lọc = 0; in và trả số kết quả.'],
        ['giaTrongKhoang','Lọc đoạn đóng; đảo đầu/cuối trả -1.'],['hoaDonTrenNguong','Lọc tổng tiền > ngưỡng, không lấy bằng.'],
        ['doanhThuTheoNgay','Đoạn ngày hợp lệ; trả bool, ghi tổng qua tham chiếu tong.']], [5,11])
    p(d,'Bộ mẫu cho tổng doanh thu 150000; tồn 45; trung bình 50000; 6 mã SP và 3 HD. SP05 cao nhất 60000; SP04 và SP06 cùng thấp nhất 10000. HD01 lớn nhất 80000; HD03 nhỏ nhất 10000.')
    p(d,'Doanh thu ngày 02/11/2026 = 70000. Không so trực tiếp chuỗi ngày vì 01/12 có thể xếp trước 30/11 theo chữ; đổi thành 20261201 và 20261130 mới so đúng thời gian. Tìm cực trị không cần gọi sắp xếp.')
    p(d,'Khi thi: giải thích cộng dồn, đếm, chống chia 0 và hai lượt in đồng hạng. Test nằm trong ThongKe/TestThongKe.cpp. Toàn bộ hàm thống kê chỉ đọc, không tự sửa kho hay hóa đơn.')

    page(d,'TV3 Đặc tả chương trình chính và file')
    p(d,'main.cpp: chọn file → tạo danh sách → nạp nếu file tồn tại → lặp menu → lưu khi chọn 4 hoặc 0 → dọn bộ nhớ. Menu đọc lại cần nhập DOC. File sai ở khởi động làm chương trình dừng để người dùng sửa hoặc chọn file khác.')
    p(d,'LuuTru.cpp gọi docSanPham/ghiSanPham của TV1 và docHoaDon/ghiHoaDon của TV2. docDuLieu dựng danh sách tạm, hợp lệ mới thay dữ liệu chính; sai thì chỉ dọn tạm. luuDuLieu kiểm tra, ghi .tmp, đóng và thay file chính.')
    code(d,'SIEUTHI 1\nSANPHAM 1\n"SP01" "Sua tuoi" "Do uong" "Hop" 30000 8\nHOADON 1\n"HD01" "01/11/2026" 60000 1\n"SP01" "Sua tuoi" 30000 2\nEND')
    p(d,'Trong ví dụ file này tồn hiện tại là 8, không phải 10. Nếu đọc rồi lại trừ lượng 2 của HD01 thì còn 6 và sai. 1 sau HOADON là số hóa đơn; 1 cuối dòng HD01 là số dòng chi tiết của riêng hóa đơn đó.')
    p(d,'Demo.cpp tạo danh sách riêng, lần lượt gọi nhập/in, bốn tìm kiếm, bốn sắp xếp, bốn cực trị, năm phép tổng/trung bình/đếm, năm thống kê, CRUD và lưu/đọc. Demo ghi vào build/demo, không thay bản lưu đang làm việc.')
    p(d,'Bản đầy đủ: lọc ChuongTrinh và DungChung trong phụ lục HTML. Test file nằm tại ChuongTrinh/TestLuuTru.cpp; bộ test console ở tools/kiem_thu_console.py; TestMain.cpp chỉ ghép các nhóm kiểm thử.')

    page(d,'Quy ước chung và kịch bản bảo vệ')
    table(d,['Câu hỏi','Cách giải thích ngắn'],[
        ['Áp dụng CTDL nào','Danh sách liên kết đơn tự cài, cả sản phẩm, hóa đơn và danh sách chi tiết lồng nhau.'],
        ['Tại sao chia thư mục','Đúng ranh giới nghiệp vụ; mỗi người có code, test và hướng dẫn riêng; .h là giao diện phối hợp.'],
        ['Tối ưu ở đâu','Dùng lại hàm, chỉ tính trường cần thiết, cực trị O(n), hạn chế bản sao và kiểm tra trước khi sửa kho.'],
        ['Vì sao Selection Sort','Dễ viết, dễ trình bày, không cần mảng phụ; O(n²) phù hợp quy mô bài tập giới hạn.'],
        ['Có người chưa biết code','Đọc từ vựng, vẽ node, theo ví dụ tay, rồi đối chiếu từng số dòng trong phụ lục HTML.']], [4.5,11.5])
    p(d,'Thứ tự tập chung: TV1 giới thiệu bài toán và node sản phẩm → TV2 trình bày hóa đơn và kho → TV3 thống kê, menu và file → mỗi người chạy test của mình → cả nhóm chạy demo và kiểm thử tích hợp.')
    p(d,'Bàn giao giữa người viết: không đổi tên trường/hàm ở .h tùy ý; mọi thay đổi giá và tồn phải theo giới hạn chung; không giữ con trỏ sản phẩm để dùng sau khi sắp xếp; không sao chép sở hữu chi tiết; không đọc file bằng cách bán lại.')
    p(d,'Phân biệt phần cần học: .cpp nghiệp vụ là thuật toán chính; Test...cpp là mã kiểm tra; tools/tao_tai_lieu.py và tao_chu_giai.py chỉ tạo tài liệu, không phải phần thuật toán cần trình bày trong môn học.')
    p(d,'Thông tin cần nhóm điền trước khi nộp: họ tên, mã sinh viên, lớp, giảng viên và logo nếu yêu cầu. Thư mục nộp đổi theo quy tắc CTDL-BTL-02-HoTenSinhVien hoặc hướng dẫn cụ thể của lớp.')
    giao_dien(d, 'specification')
    d.save(OUT/'DacTaVaPhanCong.docx')


def testing():
    d=new_doc('Hướng dẫn chạy và kiểm thử đề 02','Tài liệu dùng để mở dự án, tập thao tác và đối chiếu kết quả. Các số PASS bên dưới lấy từ chương trình đã chạy; bảng ca kiểm tra tách theo đúng phần việc của ba thành viên.')
    h(d,'Chuẩn bị và chạy nhanh')
    p(d,'Cần Windows PowerShell và g++ hỗ trợ C++17 hoặc Visual Studio C++ Build Tools. Mở cửa sổ lệnh tại thư mục chứa README.md; không chạy từ riêng thư mục SanPham hoặc HoaDon.')
    code(d,'.\\build.ps1 -Test\n.\\build\\SieuThi.exe\n.\\build\\SieuThi.exe --demo')
    p(d,'Nếu PowerShell chặn chạy script, dùng: powershell -ExecutionPolicy Bypass -File .\\build.ps1 -Test. Lệnh chỉ áp dụng cho tiến trình này. Không cần tải thư viện C++ ngoài.')
    giao_dien(d, 'testing')
    h(d,'Chạy phần của từng người')
    code(d,'.\\build\\KiemThu.exe SanPham\n.\\build\\KiemThu.exe HoaDon\n.\\build\\KiemThu.exe ThongKe\n.\\build\\KiemThu.exe LuuTru')
    p(d,f'Kết quả bàn giao ngày 30/11/2026: {len(AUTO)}/{len(AUTO)} kiểm tra hàm và {len(UI)}/{len(UI)} kịch bản menu đạt, tổng {TOTAL} PASS. Biên dịch bằng MSVC trên Windows. Các lệnh g++ và CMake trong README là lựa chọn tự biên dịch, chưa được chạy ở máy Linux/macOS trong lần bàn giao này.')
    p(d,'File log: docs/KetQuaBienDichVaTest.txt. Chi tiết từng khẳng định: docs/KetQuaTuDong.tsv. Input/output console đầy đủ sau khi chạy lại nằm trong build/test-console/UIxx/input.txt và output.txt.')

    page(d,'Dữ liệu mẫu và cách đọc menu')
    table(d,['SP','Giá','Tồn','HD đã có'],[
        ['SP01',30000,8,'HD01 bán 2'],['SP02',20000,4,'HD01 bán 1'],['SP03',25000,20,'Chưa bán'],
        ['SP04',10000,0,'HD03 bán 1'],['SP05',60000,3,'HD02 bán 1'],['SP06',10000,10,'Chưa bán']], [2,3,2,9])
    p(d,'HD01 ngày 01/11/2026 tổng 80000. HD02 và HD03 ngày 02/11/2026 lần lượt 60000 và 10000. Tồn trên là tồn sau bán. Không sửa file để cộng lại lượng đã bán.')
    table(d,['Menu chính','Cách dùng'],[
        ['1 Sản phẩm','Nhập nhiều, in, thêm, sửa, xóa, tìm mã, tìm tên, sắp xếp.'],['2 Hóa đơn','Nhập nhiều, in, thêm, sửa toàn bộ, xóa hoàn kho, tìm mã, tìm ngày.'],
        ['3 Thống kê','Mười lựa chọn bao phủ cực trị, tổng/đếm và lọc điều kiện.'],['4 Lưu','Lưu sản phẩm, hóa đơn và chi tiết cùng một bản.'],
        ['5 Đọc lại','Nhập DOC để bỏ thay đổi chưa lưu và đọc lại file.'],['6 Demo','Chạy riêng dữ liệu minh họa; 0 lưu và thoát chương trình.']], [3.6,12.4])
    p(d,'Để thử mà không ảnh hưởng bản mẫu: .\\build\\SieuThi.exe data\\ThuNghiem.txt. Nếu file chưa có, chương trình bắt đầu rỗng. Muốn thử trên mẫu thì sao chép SieuThi.txt sang tên mới trước khi chạy.')

    page(d,'Ca thao tác tay cho TV1 và TV2')
    table(d,['Ca và cách nhập','Kết quả mong đợi'],[
        ['TV1 Menu 1 → 3; SP07, Keo, Thuc pham, Goi, 5000, 10','Báo Da them; tìm mã SP07 thấy giá 5000, tồn 10.'],
        ['TV1 Nhập lại SP07 hoặc giá âm','Trùng mã bị từ chối. Giá âm yêu cầu nhập lại; không tạo node lỗi.'],
        ['TV1 Chọn sắp 1 đến 4, chiều tăng/giảm','Thứ tự đúng toàn danh sách; tổng tiền và kho không đổi.'],
        ['TV2 Trên bản mẫu, thêm HD04 ngày 03/11/2026, SP01 × 3','HD04 tổng 90000, kho SP01 từ 8 xuống 5.'],
        ['TV2 Sửa HD04 thành SP01 × 6','Kho từ 5 xuống 2, tổng 180000.'],
        ['TV2 Sửa tiếp thành SP01 × 9','Từ chối; kho vẫn 2, hóa đơn vẫn bán 6.'],
        ['TV2 Xóa HD04 đang bán 6','Hoàn kho SP01 về 8; HD04 không còn.'],
        ['TV2 HD mới gồm SP02 × 1 và SP04 × 1','SP04 hết hàng; từ chối cả HD, SP02 vẫn tồn 4.']], [8,8])
    p(d,'Sửa hóa đơn phải nhập lại mã, ngày và toàn bộ dòng hàng muốn giữ. Mã SP gõ 0 trong lúc nhập dòng để hủy bản nháp. Nhập nhiều đối tượng là thêm liên tiếp từng bản ghi; một bản sai không xóa các bản đã nhập thành công trước đó.')

    page(d,'Ca thao tác tay cho TV3')
    table(d,['Đầu vào trên mẫu','Kết quả mong đợi'],[
        ['Thống kê tổng hợp','Doanh thu 150000, tồn 45, TB 50000, 6 SP, 3 HD.'],['SP giá cao nhất / thấp nhất','SP05 / đồng hạng SP04 và SP06.'],
        ['HD lớn nhất / nhỏ nhất','HD01 80000 / HD03 10000.'],['Tồn dưới 5 / hết hàng','SP02 SP04 SP05 / SP04.'],
        ['Giá [10000,25000]','SP02 SP03 SP04 SP06, gồm hai biên.'],['HD > 60000','Chỉ HD01; không lấy HD02 bằng ngưỡng.'],
        ['Ngày [02/11/2026,02/11/2026]','70000.'],['Ngày sai 31/02 hoặc đoạn giá 30000 đến 10000','Báo khoảng không hợp lệ, không sửa dữ liệu.'],
        ['Lưu → đọc lại nhiều lần','Mọi trường giữ nguyên, kho không bị trừ thêm.'],['File khởi động sai tiêu đề','Dừng, báo không nạp được, không ghi đè file đó.']], [7.3,8.7])
    picture(d,'tong_hop.png',width=14.5,caption='Kết quả thực tế của kịch bản UI01')

    page(d,'Kết quả từng kiểm tra hàm')
    p(d,'Mỗi dòng dưới đây tương ứng một lời gọi kiemTra trong Test...cpp. Cột nội dung nêu khẳng định cần đúng; PASS nghĩa là điều kiện đó đã đúng khi chạy. Những ca thất bại nghiệp vụ còn so sánh toàn bộ dữ liệu trước và sau để phát hiện thay đổi một phần.')
    table(d,['Mã','Khẳng định đã kiểm tra','Kết quả'],[[x['Ma'],x['Noi dung kiem tra'],x['Ket qua']] for x in AUTO],[3.0,11.4,1.6],padding=45)

    page(d,'Kịch bản kiểm tra console và bản ghi')
    table(d,['Mã','Kịch bản đã chạy','Kết quả'],[[x['id'],x['noi_dung'],x['ket_qua']] for x in UI],[1.7,12.7,1.6])
    p(d,'Chạy lại bằng Python 3 sau khi biên dịch: python tools/kiem_thu_console.py. Script tạo bản sao file theo từng ca trong build/test-console; ghi cả input.txt và output.txt; kiểm tra mã kết thúc và các đoạn kết quả mong đợi.')
    p(d,'UI07 kết thúc đầu vào giữa bản nháp: hóa đơn đang nhập bị bỏ, các hóa đơn trước vẫn được lưu. UI08 so sánh file trước/sau để chắc chắn file hỏng không bị thay. Script còn đối chiếu SHA256 của data/SieuThi.txt để phát hiện test vô tình sửa dữ liệu mẫu.')
    p(d,'Cách xem một ca: mở thư mục UI05; input.txt là các dòng đã gõ, mỗi dòng trả lời một câu hỏi; output.txt là nội dung chương trình in. Đọc từ trên xuống như đang thao tác trực tiếp trên menu.')

    page(d,'Phân tích lỗi và kiểm tra trước khi nộp')
    table(d,['Hiện tượng','Cách xử lý'],[
        ['Không tìm thấy bộ biên dịch','Cài bộ C++ của Visual Studio hoặc g++ C++17; chạy lại build.ps1.'],
        ['Không đọc được data','Đứng tại thư mục gốc hoặc truyền đường dẫn file cụ thể.'],['Trùng mã hoặc không đủ kho','Kiểm tra dữ liệu đầu vào, không sửa code để bỏ điều kiện.'],
        ['Không lưu được','Kiểm tra thư mục có quyền ghi, file không bị khóa; khắc phục rồi chọn lưu lại.'],
        ['Tên tiếng Việt tìm không ra','Gõ đúng dấu; chỉ chữ ASCII được bỏ phân biệt hoa thường.'],['Thay code xong tài liệu sai dòng','Chạy tools/tao_chu_giai.py để tạo lại phụ lục số dòng.']], [5,11])
    d.save(OUT/'HuongDanChayVaKiemThu.docx')


def giao_dien(d, loai):
    h(d,'Giao diện cửa sổ Windows')
    p(d,'Bấm đúp ChayChuongTrinh.bat để mở cửa sổ hoặc chạy .\\build\\SieuThiGiaoDien.exe từ thư mục dự án. ChayDemo.bat mở bản sao tại build/demo-gui/SieuThi.txt để tập. Đường dẫn đang dùng hiện ở đầu cửa sổ. Đóng chương trình trước khi biên dịch lại để tránh khóa file EXE.')
    p(d,'Ba trang Sản phẩm, Hóa đơn, Thống kê có bảng, ô nhập và nút thao tác. Cửa sổ viết bằng Win32 C++, không cần thư viện ngoài. Bảng chỉ hiển thị; nguồn dữ liệu chính vẫn là các node danh sách liên kết đơn. Bản console vẫn có thể chạy bằng ChayConsole.bat.')
    if loai in ('report','specification'):
        table(d,['Người','Phần giao diện sở hữu','Nhiệm vụ'],[
            ['TV1','SanPham/GiaoDienSanPham.cpp','Đọc ô; gọi CRUD và Selection Sort; cập nhật bảng sản phẩm.'],
            ['TV2','HoaDon/GiaoDienHoaDon.cpp','Bản nháp chi tiết; thêm/sửa/hủy hóa đơn; xem và tìm hóa đơn.'],
            ['TV3','ThongKe/GiaoDienThongKe.cpp và GiaoDien/','Tham số thống kê; cửa sổ chung; sự kiện; lưu và đọc file.']],[1.4,7.0,7.6])
        p(d,'Windows gửi mã nút qua WM_COMMAND, chương trình gọi hàm xuLy của trang. WM_NOTIFY báo dòng bảng vừa chọn. HWND là mã nhận diện control. std::ostream& out mặc định là console; cửa sổ truyền ostringstream để nhận chuỗi kết quả từ cùng thuật toán thống kê. Không sao chép node nháp bằng con trỏ sở hữu của hóa đơn gốc.')
    if loai == 'testing':
        table(d,['Trang','Trình tự thao tác cơ bản'],[
            ['Sản phẩm','Nhập mới → điền sáu ô → Thêm. Chọn dòng → đổi ô → Sửa đã chọn. Chọn tiêu chí, tăng/giảm → Sắp xếp. Tìm mã/tên → Tìm; Hiện tất cả để bỏ lọc.'],
            ['Hóa đơn','Nhập mới → mã và ngày → chọn hàng, số lượng → Thêm dòng hàng → Thêm HD. Muốn đổi lượng: chọn chi tiết, Bỏ dòng đã chọn, thêm lại; bấm Sửa HD để ghi. Hủy HD và hoàn kho phải xác nhận.'],
            ['Thống kê','Chọn nội dung. Tổng hợp/cực trị/hết hàng không cần ô A B. Tồn thấp hoặc HD lớn hơn ngưỡng dùng A; giá và ngày dùng cả A B. Bấm Xem kết quả.'],
            ['File','Lưu dữ liệu ghi các hóa đơn đã hoàn tất. Đọc lại file hỏi xác nhận rồi bỏ thay đổi và bản nháp. Đóng cửa sổ hỏi lưu nếu có dấu sao.']],[2.6,13.4])
        p(d,'Ngày nhập dd/mm/yyyy; tiền và lượng nhập số nguyên không có dấu phân cách hàng nghìn. Nháp chưa trừ kho. Không mở đồng thời hai bản chương trình trên một file. Hướng dẫn đầy đủ và kịch bản bảo vệ ở docs/HuongDanGiaoDien.md.')
        h(d,'Kiểm thử sự kiện cửa sổ')
        p(d,f'Đã chạy {len(GUI)} ca bên dưới bằng KiemThuGiaoDien.exe, được build.ps1 -Test gọi tự động. Test tạo control thật nhưng không hiện cửa sổ, gửi sự kiện nút và kiểm tra bảng, node, tiền, tồn và file. Riêng bản test tự đồng ý xác nhận và ghi thông báo lỗi vào chuỗi; bản sử dụng bình thường vẫn hiện hộp hỏi. Bản ghi: docs/KetQuaGiaoDien.tsv. Cần quan sát trực tiếp để đánh giá bố cục và thao tác bàn phím.')
        table(d,['Mã','Nội dung kiểm tra','Kết quả'],[[x['Ma'],x['Noi dung kiem tra'],x['Ket qua']] for x in GUI],[1.6,12.8,1.6])
    else:
        p(d,f'Kiểm thử bổ sung cho cửa sổ có {len(GUI)} ca PASS: nạp bảng, tìm, bản nháp chưa trừ kho, thêm/sửa/hủy hóa đơn, lỗi số, vượt kho, ngày sai, lưu và đọc lại. Chi tiết ở docs/KetQuaGiaoDien.tsv và tài liệu hướng dẫn chạy.')
    if loai != 'specification':
        p(d,'Demo ba người: TV1 thêm SP07 giá 5000 tồn 10, tìm và sắp xếp. TV2 lập HD07 bán 3 thì tổng 15000 tồn 7; sửa thành 5 thì tổng 25000 tồn 5; hủy thì tồn về 10. TV3 chạy thống kê, thử dữ liệu sai, lưu rồi mở lại. Mỗi người mở đúng file nghiệp vụ và file giao diện của mình để giải thích nút gọi hàm nào.')
    if loai in ('report','testing'):
        for name, caption in [('ui_san_pham.png','Giao diện sản phẩm chụp từ chương trình đang chạy'),('ui_hoa_don.png','Giao diện hóa đơn với bảng chi tiết chụp từ chương trình đang chạy'),('ui_thong_ke.png','Giao diện thống kê chụp từ chương trình đang chạy')]:
            if (IMG/name).exists():
                picture(d,name,width=15.5,caption=caption)


def contract():
    with ZipFile(TEMPLATE) as z:
        inventory=[{'part':n,'bytes':len(z.read(n)),'sha256':hashlib.sha256(z.read(n)).hexdigest()} for n in z.namelist()]
    (ROOT/'tools/templates/inventory.json').write_text(json.dumps(inventory,indent=2),encoding='utf-8')
    digest=hashlib.sha256(TEMPLATE.read_bytes()).hexdigest()
    (ROOT/'tools/templates/artifact.md').write_text(f'''# Quy ước kế thừa mẫu báo cáo

Nguồn giữ nguyên: tools/templates/BaoCaoMau.docx, chuyển từ bản DOC người dùng cung cấp bằng Word. SHA256 {digest}. Mẫu gốc hai trang, một section; ảnh kiểm tra ở tmp/qa/template-1.png và template-2.png. Bản DOC ở Downloads không bị thay đổi.

Khổ A4 20,9903 × 29,7039 cm. Lề trên/dưới 2,5012 cm, trái 3,0004 cm, phải 2,0003 cm. Một cột; khung kép ở trang đầu; giữ sectPr và pgBorders của mẫu. Bìa căn giữa, Times New Roman 14; đề tài 20 để chứa tên đề tài; danh sách nhóm thay ô tên tác giả. Ô logo để trống khi chưa có logo chính thức. Giảng viên, tên và lớp là ô điền. Được bỏ ba đoạn trống để danh sách ba người vừa bìa.

Bố cục thân bài theo sáu mục mẫu: xác định bài toán; CTDL và Input/Output; thuật toán và sơ đồ; lập trình; kiểm thử và ảnh; tối ưu. Bổ sung mục lục và phân công sau bìa, kết luận trong phần 6 và tham khảo cuối. Được lặp mẫu đoạn, bảng và trang để đủ nội dung thật. Thân bài Times New Roman 14, heading đậm 14, code Consolas 9, bảng 11. Các phần mới dùng cùng khổ và lề. Số trang ở chân trang và TOC được Word cập nhật.

Các vị trí được sửa: word/document.xml (các ô bìa và toàn thân mẫu trang 2), styles.xml (định nghĩa heading/code), settings.xml (cập nhật trường), core/app properties (thông tin tài liệu), quan hệ/nội dung để thêm ảnh, footer và field. Giữ nguyên theme, webSettings và numbering; cho phép fontTable thêm Consolas để hiển thị code khi Word cập nhật trường. Inventory kèm SHA256 cho mọi part nằm ở inventory.json. Không có hình hoặc bảng gốc cần giữ. Bìa và sáu mục chính là các thành phần nguồn phải nhận ra được khi so ảnh.

Kiểm tra: giữ hash nguồn; giữ hình học và khung bìa; không còn văn bản hướng dẫn mẫu trong phần nội dung; điền đủ sáu phần; ảnh chạy lấy từ log thật, có chú thích; xem tất cả trang sau xuất Word và render Poppler. Máy không có LibreOffice nên renderer chuẩn báo thiếu soffice; dùng Word COM xuất PDF rồi Poppler tạo PNG để kiểm tra thay thế.

Cập nhật theo yêu cầu người dùng ngày 30/11/2026: bản xuất dùng A4 đúng 21 × 29,7 cm; lề trái 3 cm, phải 2 cm, trên và dưới 2 cm. Giữ khung bìa nhưng cho phép thay pgSz, pgMar; bỏ ngắt trang ở các mục để nội dung nối tiếp. Chỉ bìa, mục lục và bắt đầu phần 1 tách trang. Ghép các dòng code cùng một khối và giữ tiêu đề bảng với dòng đầu. Đưa phần giới thiệu tệp hỗ trợ vào trang mục lục để tránh một trang cuối quá trống.
''',encoding='utf-8')


if __name__=='__main__':
    assert all(x['Ket qua']=='PASS' for x in AUTO) and all(x['ket_qua']=='PASS' for x in UI)
    IMG.mkdir(exist_ok=True)
    console_image('tong_hop.png','Ket qua chay thong ke tren du lieu mau',[
        'Tong doanh thu: 150000 VND','Tong ton kho: 45','Trung binh hoa don: 50000.00 VND','So ma san pham: 6','So hoa don: 3'])
    console_image('test.png','Trich ket qua kiem thu da chay',[
        '[PASS] HD05 Dong sau het hang thi ca hoa don khong thay doi',
        '[PASS] HD08 Sua 3 thanh 6 chi tru them 3',
        '[PASS] FILE02 Luu doc khop tat ca truong khong tru kho lan hai',
        f'KET QUA: {len(AUTO)} PASS, 0 FAIL',f'Kiem thu console: {len(UI)}/{len(UI)} PASS'])
    diagram('danh_sach.png',['head','SP01 | next','SP02 | next','nullptr'])
    diagram('hoa_don.png',['head','HD01 | next','HD02 | next','nullptr'],True)
    flow_image();contract();report();specification();testing()
    from chinh_bo_cuc import main as chinh_bo_cuc
    chinh_bo_cuc()
    print('Da tao 3 tai lieu Word.')
