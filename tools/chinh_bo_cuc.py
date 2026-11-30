"""Chinh le va ngat trang tren cac DOCX da co, giu nguyen noi dung."""
from pathlib import Path
from docx import Document
from docx.shared import Cm
from docx.oxml.ns import qn

ROOT = Path(__file__).resolve().parents[1]
TRANG_MOI = {
    'MỤC LỤC', '1 XÁC ĐỊNH BÀI TOÁN',
}


def main():
    for path in (ROOT/'output/documents').glob('*.docx'):
        doc=Document(path)
        for sec in doc.sections:
            sec.page_width=Cm(21); sec.page_height=Cm(29.7)
            sec.top_margin=Cm(2); sec.bottom_margin=Cm(2)
            sec.left_margin=Cm(3); sec.right_margin=Cm(2)
        # Mot so file Word da doi ten style sau khi cap nhat muc luc.
        # Xac dinh muc can tach trang theo tieu de, khong phu thuoc ten style.
        paragraphs=list(doc.paragraphs)
        removed=0
        for i,para in enumerate(paragraphs):
            breaks=para._p.findall('.//'+qn('w:br'))
            if not any(x.get(qn('w:type'))=='page' for x in breaks):continue
            next_heading=next((p.text.strip() for p in paragraphs[i+1:] if p.text.strip()),'')
            if next_heading in TRANG_MOI:continue
            for br in breaks:
                if br.get(qn('w:type'))=='page':br.getparent().remove(br)
            if not para.text.strip() and not para._p.findall('.//'+qn('w:drawing')):
                para._p.getparent().remove(para._p)
            removed+=1
        # Giu hinh va chu thich lien nhau khi noi dung tu chay sang trang tiep.
        all_paragraphs=doc.paragraphs
        for i,para in enumerate(all_paragraphs):
            para.paragraph_format.widow_control=True
            if para._p.findall('.//'+qn('w:drawing')):
                para.paragraph_format.keep_with_next=True
            if para.style.name=='Code':
                para.paragraph_format.keep_with_next=(i+1<len(all_paragraphs) and all_paragraphs[i+1].style.name=='Code')
        # Khong de hang tieu de bang nam le loi o cuoi trang.
        for t in doc.tables:
            for cell in t.rows[0].cells:
                for para in cell.paragraphs:para.paragraph_format.keep_with_next=True
        # Dua huong dan ve tep kem theo vao phan dau, tan dung trang muc luc.
        if path.stem=='BaoCao_BTL_De02_Nhom3':
            paragraphs=list(doc.paragraphs)
            help_index=next((i for i,p in enumerate(paragraphs) if p.text.strip()=='Tệp kèm theo phục vụ học và bảo vệ'),None)
            chapter=next(p for p in paragraphs if p.text.strip()=='1 XÁC ĐỊNH BÀI TOÁN')
            if help_index is not None and help_index>paragraphs.index(chapter):
                target=chapter._p.getprevious()
                for para in paragraphs[help_index:help_index+3]:target.addprevious(para._p)
        doc.save(path)
        print(f'{path.name}: A4, trai 3, phai 2, tren duoi 2 cm; bo {removed} ngat trang nho')


if __name__=='__main__':main()
