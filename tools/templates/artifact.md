# Quy ước kế thừa mẫu báo cáo

Nguồn giữ nguyên: tools/templates/BaoCaoMau.docx, chuyển từ bản DOC người dùng cung cấp bằng Word. SHA256 c7410f2522320a5d41105e00eb13edf2ed2ff8b27a5c5b0af92ede7567653fdb. Mẫu gốc hai trang, một section; ảnh kiểm tra ở tmp/qa/template-1.png và template-2.png. Bản DOC ở Downloads không bị thay đổi.

Khổ A4 20,9903 × 29,7039 cm. Lề trên/dưới 2,5012 cm, trái 3,0004 cm, phải 2,0003 cm. Một cột; khung kép ở trang đầu; giữ sectPr và pgBorders của mẫu. Bìa căn giữa, Times New Roman 14; đề tài 20 để chứa tên đề tài; danh sách nhóm thay ô tên tác giả. Ô logo để trống khi chưa có logo chính thức. Giảng viên, tên và lớp là ô điền. Được bỏ ba đoạn trống để danh sách ba người vừa bìa.

Bố cục thân bài theo sáu mục mẫu: xác định bài toán; CTDL và Input/Output; thuật toán và sơ đồ; lập trình; kiểm thử và ảnh; tối ưu. Bổ sung mục lục và phân công sau bìa, kết luận trong phần 6 và tham khảo cuối. Được lặp mẫu đoạn, bảng và trang để đủ nội dung thật. Thân bài Times New Roman 14, heading đậm 14, code Consolas 9, bảng 11. Các phần mới dùng cùng khổ và lề. Số trang ở chân trang và TOC được Word cập nhật.

Các vị trí được sửa: word/document.xml (các ô bìa và toàn thân mẫu trang 2), styles.xml (định nghĩa heading/code), settings.xml (cập nhật trường), core/app properties (thông tin tài liệu), quan hệ/nội dung để thêm ảnh, footer và field. Giữ nguyên theme, webSettings và numbering; cho phép fontTable thêm Consolas để hiển thị code khi Word cập nhật trường. Inventory kèm SHA256 cho mọi part nằm ở inventory.json. Không có hình hoặc bảng gốc cần giữ. Bìa và sáu mục chính là các thành phần nguồn phải nhận ra được khi so ảnh.

Kiểm tra: giữ hash nguồn; giữ hình học và khung bìa; không còn văn bản hướng dẫn mẫu trong phần nội dung; điền đủ sáu phần; ảnh chạy lấy từ log thật, có chú thích; xem tất cả trang sau xuất Word và render Poppler. Máy không có LibreOffice nên renderer chuẩn báo thiếu soffice; dùng Word COM xuất PDF rồi Poppler tạo PNG để kiểm tra thay thế.

Cập nhật theo yêu cầu người dùng ngày 30/11/2026: bản xuất dùng A4 đúng 21 × 29,7 cm; lề trái 3 cm, phải 2 cm, trên và dưới 2 cm. Giữ khung bìa nhưng cho phép thay pgSz, pgMar; bỏ ngắt trang ở các mục để nội dung nối tiếp. Chỉ bìa, mục lục và bắt đầu phần 1 tách trang. Ghép các dòng code cùng một khối và giữ tiêu đề bảng với dòng đầu. Đưa phần giới thiệu tệp hỗ trợ vào trang mục lục để tránh một trang cuối quá trống.
