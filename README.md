# Chương trình Quản lý Thư viện (C++)

Đồ án Tin học, Học kỳ I (2026–2027). Giảng viên: **Lương An Vinh**.

| Họ tên | MSSV |
|---|---|
| Nguyễn Hoàng Minh | DH52400644 |
| Huỳnh Trọng Nghĩa | DH52400660 |

Ứng dụng console quản lý sách, độc giả và mượn trả, dùng để thực hành cấu trúc dữ liệu và giải thuật.

## Chức năng

- Sách: thêm, tìm theo ISBN, xóa, in theo ISBN (AVL) hoặc theo tên (BST)
- Độc giả: thêm, tìm theo CMND, xóa, in danh sách (Hash Table)
- Mượn/trả: tối đa 3 cuốn đang mượn, chặn mượn khi có phiếu quá hạn, phạt 5.000 VND/ngày trễ
- Lịch sử giao dịch trong phiên chạy (mảng động)
- Gợi ý sách cùng thể loại (BFS/DFS), top 10 sách và độc giả
- Lưu và đọc dữ liệu bằng file nhị phân

## Cấu trúc dữ liệu

| Cấu trúc | Dùng cho | Độ phức tạp |
|---|---|---|
| AVL Tree | Sách theo ISBN | Tìm/thêm/xóa O(log n) |
| BST | Sách theo tên | Trung bình O(log n)/thao tác, xấu nhất O(n) |
| Hash Table (separate chaining, 101 ngăn) | Độc giả theo CMND | Trung bình O(1), xấu nhất O(n) |
| Danh sách liên kết đơn | Phiếu mượn | Tìm và thêm cuối O(n) |
| Mảng động | Lịch sử giao dịch | Truy cập O(1), thêm cuối O(1) khấu hao |
| Đồ thị danh sách kề | Gợi ý cùng thể loại | Dựng O(V²), duyệt O(V+E) |

## Cấu trúc thư mục

```
QuanLyThuVien/
├── include/
│   ├── MoHinhDuLieu.h          # struct Book, Reader, Loan, Transaction
│   ├── CauTrucSach.h           # AVL, BST
│   ├── BangBamDocGia.h         # bảng băm độc giả
│   ├── LichSuMuonTra.h         # danh sách phiếu mượn, mảng lịch sử
│   ├── DoThiSach.h             # đồ thị sách
│   └── QuanLyTapTin.h          # đọc/ghi file
├── src/
│   ├── main.cpp                # menu và nghiệp vụ
│   ├── cau_truc_sach.cpp
│   ├── bang_bam_doc_gia.cpp
│   ├── lich_su_muon_tra.cpp
│   ├── do_thi_sach.cpp
│   └── quan_ly_tap_tin.cpp
├── data/
│   ├── books.txt               # dữ liệu nhị phân
│   ├── readers.txt
│   └── loans.txt
├── docs/
│   ├── SRS.pdf
│   └── Design.docx
├── tests/
│   ├── tests.txt               # ca kiểm thử
│   └── checklist.txt           # checklist nghiệm thu
├── Makefile
├── .gitignore
└── README.md
```

## Biên dịch và chạy

Yêu cầu g++ hỗ trợ C++11. Chạy từ thư mục gốc của project (nơi chứa `data/`):

```bash
make
./library.exe
```

Nếu máy không có `make`:

```bash
g++ -std=c++11 -Wall -Iinclude src/*.cpp -o library.exe
```

## Menu

| Phím | Chức năng |
|---|---|
| 1 | Quản lý sách |
| 2 | Quản lý độc giả |
| 3 | Mượn/trả sách |
| 4 | Lịch sử giao dịch |
| 5 | Lưu file |
| 6 | So sánh Hash và tìm tuần tự |
| 7 | Gợi ý và thống kê |
| 0 | Lưu và thoát |

## Lỗi đã biết

- Vẫn xóa được sách hoặc độc giả đang có phiếu mượn.
- Lịch sử giao dịch không được lưu ra file.

## Tiến độ

| Tuần | Nội dung | Trạng thái |
|---:|---|---|
| 1 | Git, SRS, cấu trúc thư mục | ✅ |
| 2 | Thiết kế, struct | ✅ |
| 3 | AVL, BST | ✅ |
| 4 | Hash Table | ✅ |
| 5 | Linked List, mảng động, file I/O | ✅ |
| 6 | Mượn, trả, tính phạt | ✅ |
| 7 | Graph, BFS/DFS, top 10 | ✅ |
| 8 | Trie, tích hợp, demo | ⬜ |
| 9 | Unit test, bảng so sánh, hướng dẫn sử dụng | ⬜ |
| 10 | Báo cáo, video, slide, nộp | ⬜ |


