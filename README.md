# Chương Trình Quản Lý Thư Viện (C++)

**Đồ án Tin học. Học kỳ I (2026-2027).**

**Giảng viên:** Lương An Vinh.


**Người thực hiện 1:** Nguyễn Hoàng Minh

**MSSV:** DH52400644

**Người thực hiện 2:** Huỳnh Trong Nghĩa

**MSSV:** DH52400660

## 1. Giới thiệu & Mục tiêu đồ án

Dự án Quản lý Thư viện được xây dựng hoàn toàn bằng ngôn ngữ C++ (chuẩn C++11 trở lên) nhằm giải quyết bài toán quản lý sách, độc giả, và nghiệp vụ mượn/trả tại thư viện. Đặc biệt, hệ thống không sử dụng bất kỳ hệ quản trị CSDL nào (MySQL, SQL Server, SQLite,...), mà hoàn toàn tự cài đặt các Cấu trúc Dữ liệu & Giải thuật (CTDL & GT) từ đầu kết hợp với lưu trữ File nhị phân và File văn bản.

# Mục tiêu đạt được:

Vận dụng thành thạo các CTDL & GT đã học vào bài toán thực tế.

Tự nghiên cứu và hiện thực từ đầu (from scratch) một CTDL/GT mới ngoài chương trình.

Rèn luyện kỹ năng phân tích, thiết kế, cài đặt đa file (.h/.cpp), kiểm thử và viết tài liệu.

Làm chủ kỹ thuật đọc/ghi dữ liệu trên file nhị phân (.dat) và văn bản (.txt).

Thực hành làm việc nhóm, quản lý tiến độ và mã nguồn bằng Git/GitHub.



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
