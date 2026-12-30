# Chương Trình Quản Lý Thư Viện (C++)

**Đồ án Tin học. Học kỳ I (2026-2027).**

**Giảng viên:** Lương An Vinh.


**Người thực hiện 1:** Nguyễn Hoàng Minh

**MSSV:** DH52400644

**Người thực hiện 2:** Huỳnh Trong Nghĩa

**MSSV:** DH52400660

# 1. Giới thiệu & Mục tiêu đồ án

Dự án Quản lý Thư viện được xây dựng hoàn toàn bằng ngôn ngữ C++ (chuẩn C++11 trở lên) nhằm giải quyết bài toán quản lý sách, độc giả, và nghiệp vụ mượn/trả tại thư viện. Đặc biệt, hệ thống không sử dụng bất kỳ hệ quản trị CSDL nào (MySQL, SQL Server, SQLite,...), mà hoàn toàn tự cài đặt các Cấu trúc Dữ liệu & Giải thuật (CTDL & GT) từ đầu kết hợp với lưu trữ File nhị phân và File văn bản.

## Mục tiêu đạt được:

Vận dụng thành thạo các CTDL & GT đã học vào bài toán thực tế.

Tự nghiên cứu và hiện thực từ đầu (from scratch) một CTDL/GT mới ngoài chương trình.

Rèn luyện kỹ năng phân tích, thiết kế, cài đặt đa file (.h/.cpp), kiểm thử và viết tài liệu.

Làm chủ kỹ thuật đọc/ghi dữ liệu trên file nhị phân (.dat) và văn bản (.txt).

Thực hành làm việc nhóm, quản lý tiến độ và mã nguồn bằng Git/GitHub.

# 2. Các chức năng chính

3.1. Quản lý Sách

Thêm / xóa / sửa thông tin sách: ISBN, Tên sách, Tác giả, Thể loại, Năm XB, Số lượng.

Tìm kiếm chính xác theo Mã ISBN.

In toàn bộ danh mục sách được sắp xếp theo ISBN hoặc theo Tên.

Tìm kiếm sách theo tiền tố tên (Autocomplete).

Import / Export danh mục sách ra file văn bản (.txt).

3.2. Quản lý Độc giả

Thêm / xóa / sửa thông tin độc giả: CMND/CCCD, Họ tên, Email, SĐT, Loại thẻ.

Tìm kiếm nhanh độc giả theo số CMND/CCCD.

Thống kê số lượng độc giả theo từng loại thẻ.

3.3. Nghiệp vụ Mượn – Trả sách

Lập phiếu mượn: Mã phiếu, CMND, ISBN, Ngày mượn, Ngày hẹn trả.

Xử lý trả sách, cập nhật trạng thái phiếu và tự động tính tiền phạt quá hạn.

Kiểm tra chặt chẽ các ràng buộc: độc giả đang có sách quá hạn, mượn vượt số lượng cho phép, hoặc sách đã hết trong kho.

3.4. Thống kê – Báo cáo

Đếm lượt mượn theo tháng, theo thể loại và theo độc giả.

Liệt kê Top 10 sách được mượn nhiều nhất.

Liệt kê Top 10 độc giả mượn nhiều nhất.

Xuất báo cáo thống kê ra file văn bản (.txt / .csv).

3.5. Gợi ý & Tìm kiếm nâng cao

Gợi ý các đầu sách cùng thể loại dựa trên đồ thị.

Tìm kiếm sách nhanh theo tiền tố tên (Trie Autocomplete).

Gợi ý sách liên quan dựa trên lịch sử mượn của độc giả.

3.6. Lưu trữ & Sao lưu (Storage)

Tự động đọc toàn bộ dữ liệu từ file .dat khi khởi động chương trình.

Tự động ghi dữ liệu ra file khi có thay đổi hoặc khi thoát chương trình.

Hỗ trợ sao lưu (backup) dữ liệu tự động theo ngày.

# 4. Cấu trúc Dữ liệu & Giải thuật (Bắt buộc)

Mỗi thành phần của hệ thống được tối ưu hóa bằng một cấu trúc dữ liệu chuyên biệt:

#

CTDL / Giải thuật

Ứng dụng trong hệ thống

Lý do lựa chọn / Độ phức tạp kỳ vọng

1

Cây AVL (AVL Tree)

Quản lý sách theo Mã ISBN

Tự cân bằng, tìm kiếm/thêm/xóa luôn đạt $O(\log n)$

2

Cây BST

Duyệt & in danh mục sách theo Tên

Duyệt In-order cho ra danh sách đã sắp xếp

3

Bảng băm (Hash Table)

Quản lý độc giả theo CMND

Xử lý va chạm bằng Separate Chaining, tìm kiếm trung bình $O(1)$

4

Danh sách liên kết đơn

Quản lý danh sách Phiếu mượn

Thêm/xóa linh hoạt, không tốn vùng nhớ liên tiếp

5

Danh sách đặc (Mảng động)

Lưu trữ Lịch sử giao dịch

Truy xuất ngẫu nhiên nhanh $O(1)$, dễ dàng duyệt thống kê

6

Đồ thị (Danh sách kề)

Gợi ý sách cùng thể loại

Dùng thuật toán duyệt BFS / DFS tìm các đỉnh liên quan

7

File nhị phân (.dat)

Lưu trữ toàn bộ dữ liệu

Đọc/ghi trực tiếp struct, tốc độ nhanh và tiết kiệm dung lượng

##  Cấu trúc thư mục

```text
QuanLyThuVien/
├── include/       # Header files (.h)
├── src/           # Source files (.cpp)
├── data/          # File .dat, log .txt, CSV và sao lưu
│   ├── nhatky/
│   └── saoluu/
├── docs/          # SRS, Design, sơ đồ và tài liệu thiết kế
├── tests/         # Unit tests và test cases
├── .vscode/       # Cấu hình VS Code
├── Makefile
├── build.bat
├── .gitignore
└── README.md
```

| Tuần | Checklist |
|---:|---|
| 1 | - ☑ Repo Git ☑ SRS.pdf  ☑ Cấu trúc thư mục |
| 2 | - ☑ Design.pdf ☑ Sơ đồ lớp ☑ Định nghĩa struct |
| 3 | - ☑ AVL  ☑ BST ☑ Test quản lý sách |
| 4 | - ☑ Hash Table  ☑ Test quản lý độc giả |
| 5 | - ☑ LinkedList  ☑ Dynamic Array  ☑ File I/O |
| 6 | - ☑ Mượn sách  ☑ Trả sách  ☑ Tính phạt |
| 7 | - ☑ Graph  ☑ BFS/DFS  ☑ Thống kê top 10 |
| 8 | - [ ] CTDL mới  [ ] Tích hợp  [ ] Demo |
| 9 | - ☑ Unit test  ☑ Bảng so sánh  ☑ User manual |
| 10 | - [ ] Báo cáo  [ ] Video  [ ] Slide  [ ] Nộp + ký |
