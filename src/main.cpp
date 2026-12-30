#include "CauTrucSach.h"
#include "BangBamDocGia.h"
#include "LichSuMuonTra.h"
#include "QuanLyTapTin.h"
#include "DoThiSach.h"
#include <algorithm>
#include <map>
#include <cstdio>
#include <iostream>
#include <iomanip>
#include <sstream>
#include <ctime>
#include <vector>

// Lay thoi gian hien tai
static std::string nowText()
{
    std::time_t t = std::time(NULL);
    char b[32];

    std::strftime(
        b,
        sizeof(b),
        "%Y-%m-%d %H:%M:%S",
        std::localtime(&t)
    );

    return b;
}

// Nhap chuoi tu ban phim
static std::string input(const std::string& prompt)
{
    std::string s;

    std::cout << prompt;
    std::getline(std::cin, s);

    return s;
}

// Nhap so nguyen va kiem tra du lieu
static int number(const std::string& prompt)
{
    while (true)
    {
        std::string s = input(prompt);
        std::stringstream ss(s);

        int n;
        char c;

        if (ss >> n && !(ss >> c))
        {
            return n;
        }

        std::cout << "Vui long nhap so nguyen hop le.\n";
    }
}


static bool parseDate(const std::string& value, std::time_t& result)
{
    int y, m, d; char extra;
    if (std::sscanf(value.c_str(), "%d-%d-%d%c", &y, &m, &d, &extra) != 3) return false;
    std::tm t = {};
    t.tm_year = y - 1900; t.tm_mon = m - 1; t.tm_mday = d; t.tm_hour = 12;
    result = std::mktime(&t);
    std::tm* check = std::localtime(&result);
    return check && check->tm_year == y - 1900 && check->tm_mon == m - 1 && check->tm_mday == d;
}
static std::string todayDate()
{
    std::time_t now = std::time(NULL); char b[16];
    std::strftime(b, sizeof(b), "%Y-%m-%d", std::localtime(&now)); return b;
}
static int overdueDays(const std::string& dueDate, const std::string& endDate)
{
    std::time_t due, end;
    if (!parseDate(dueDate, due) || !parseDate(endDate, end)) return 0;
    double seconds = std::difftime(end, due);
    return seconds > 0 ? static_cast<int>(seconds / 86400.0) : 0;
}
static void showTop10(const std::map<std::string, int>& counts,
                      const std::map<std::string, std::string>& names,
                      const std::string& label)
{
    std::vector<std::pair<std::string, int> > rows(counts.begin(), counts.end());
    std::sort(rows.begin(), rows.end(),
        [](const std::pair<std::string, int>& a, const std::pair<std::string, int>& b) {
            return a.second != b.second ? a.second > b.second : a.first < b.first;
        });
    std::cout << "\n" << label << "\n";
    if (rows.empty()) { std::cout << "Chua co du lieu.\n"; return; }
    for (std::size_t i = 0; i < rows.size() && i < 10; ++i) {
        std::map<std::string, std::string>::const_iterator it = names.find(rows[i].first);
        std::cout << i + 1 << ". " << rows[i].first;
        if (it != names.end()) std::cout << " - " << it->second;
        std::cout << ": " << rows[i].second << " luot\n";
    }
}

// Hien thi thong tin sach
static void showBook(const Book& b)
{
    std::cout << b.isbn << " | "
        << b.title << " | "
        << b.author << " | "
        << b.genre << " | "
        << b.publicationYear
        << " | SL: " << b.quantity << "\n";
}

// Hien thi thong tin doc gia
static void showReader(const Reader& r)
{
    std::cout << r.cmnd << " | "
        << r.fullName << " | "
        << r.email << " | "
        << r.phone << " | "
        << r.cardType << "\n";
}

int main()
{
    // Khoi tao cac cau truc du lieu
    BookAVL books;
    BookNameBST nameTree;
    ReaderHash readers;
    LoanList loans;
    TransactionArray history;

    std::vector<Book> loadedBooks;
    std::vector<Reader> loadedReaders;

    // Nap du lieu sach tu file nhi phan
    if (loadBooksBinary(loadedBooks, "data/books.txt"))
    {
        for (std::size_t i = 0; i < loadedBooks.size(); ++i)
        {
            books.insert(loadedBooks[i]);
        }

        std::cout << "Da nap "
            << loadedBooks.size()
            << " sach.\n";
    }

    // Nap du lieu doc gia tu file nhi phan
    if (loadReadersBinary(loadedReaders, "data/readers.txt"))
    {
        for (std::size_t i = 0; i < loadedReaders.size(); ++i)
        {
            readers.insert(loadedReaders[i]);
        }

        std::cout << "Da nap "
            << loadedReaders.size()
            << " doc gia.\n";
    }

    std::vector<Loan> loadedLoans;
    if (loadLoansBinary(loadedLoans, "data/loans.txt"))
    {
        loans.load(loadedLoans);
    }

    bool running = true;

    // Vong lap menu chinh
    while (running)
    {
        std::cout << "\n===== QUAN LY THU VIEN =====\n";
        std::cout << "1. Quan ly sach (AVL/BST)\n";
        std::cout << "2. Quan ly doc gia (Hash Table)\n";
        std::cout << "3. Phieu muon (Linked List - demo)\n";
        std::cout << "4. Lich su giao dich (Dynamic Array)\n";
        std::cout << "5. Luu file \n";
        std::cout << "6. So sanh Hash va tim tuan tu\n";
        std::cout << "7. Thong ke va goi y sach\n";
        std::cout << "0. Luu va thoat\n";

        int c = number("Chon: ");

        // =====================================
        // 1. QUAN LY SACH
        // =====================================
        if (c == 1)
        {
            std::cout << "\n--- QUAN LY SACH ---\n";
            std::cout << "1. Them sach\n";
            std::cout << "2. Tim sach theo ISBN\n";
            std::cout << "3. Xoa sach\n";
            std::cout << "4. In sach theo ISBN (AVL)\n";
            std::cout << "5. In sach theo ten (BST)\n";

            int x = number("Chon: ");

            // Them sach
            if (x == 1)
            {
                Book b;

                b.isbn = input("ISBN: ");
                b.title = input("Ten sach: ");
                b.author = input("Tac gia: ");
                b.genre = input("The loai: ");
                b.publicationYear = number("Nam XB: ");
                b.quantity = number("So luong: ");

                if (b.isbn.empty() ||
                    b.title.empty() ||
                    b.quantity < 0 ||
                    !books.insert(b))
                {
                    std::cout << "Du lieu khong hop le hoac ISBN da ton tai.\n";
                }
                else
                {
                    nameTree.rebuild(books.all());

                    Transaction t;
                    t.transactionId = "T" + b.isbn;
                    t.type = "THEM_SACH";
                    t.dateTime = nowText();
                    t.isbn = b.isbn;
                    t.note = "Them sach: " + b.title;

                    history.add(t);

                    std::cout << "Them sach thanh cong.\n";
                }
            }

            // Tim sach theo ISBN
            else if (x == 2)
            {
                std::string key = input("Nhap ISBN: ");
                const Book* b = books.find(key);

                if (b != NULL)
                {
                    showBook(*b);
                }
                else
                {
                    std::cout << "Khong tim thay sach.\n";
                }
            }

            // Xoa sach
            else if (x == 3)
            {
                std::string key = input("ISBN can xoa: ");

                if (books.erase(key))
                {
                    nameTree.rebuild(books.all());
                    std::cout << "Da xoa sach.\n";
                }
                else
                {
                    std::cout << "Khong tim thay ISBN.\n";
                }
            }

            // In danh sach sach theo ISBN
            else if (x == 4)
            {
                std::vector<Book> v = books.all();

                for (std::size_t i = 0; i < v.size(); ++i)
                {
                    showBook(v[i]);
                }

                if (v.empty())
                {
                    std::cout << "Danh sach rong.\n";
                }
            }

            // In danh sach sach theo ten
            else if (x == 5)
            {
                nameTree.rebuild(books.all());

                std::vector<Book> v = nameTree.sortedByName();

                for (std::size_t i = 0; i < v.size(); ++i)
                {
                    showBook(v[i]);
                }

                if (v.empty())
                {
                    std::cout << "Danh sach rong.\n";
                }
            }
            else
            {
                std::cout << "Lua chon khong hop le.\n";
            }
        }

        // =====================================
        // 2. QUAN LY DOC GIA
        // =====================================
        else if (c == 2)
        {
            std::cout << "\n--- QUAN LY DOC GIA ---\n";
            std::cout << "1. Them doc gia\n";
            std::cout << "2. Tim doc gia theo CMND\n";
            std::cout << "3. Xoa doc gia\n";
            std::cout << "4. In danh sach doc gia\n";

            int x = number("Chon: ");

            // Them doc gia
            if (x == 1)
            {
                Reader r;

                r.cmnd = input("CMND: ");
                r.fullName = input("Ho ten: ");
                r.email = input("Email: ");
                r.phone = input("So dien thoai: ");
                r.cardType = input("Loai the: ");

                if (r.cmnd.empty() ||
                    r.fullName.empty() ||
                    !readers.insert(r))
                {
                    std::cout << "Du lieu khong hop le hoac CMND da ton tai.\n";
                }
                else
                {
                    Transaction t;

                    t.transactionId = "R" + r.cmnd;
                    t.type = "THEM_DOC_GIA";
                    t.dateTime = nowText();
                    t.readerCmnd = r.cmnd;
                    t.note = "Them doc gia: " + r.fullName;

                    history.add(t);

                    std::cout << "Them doc gia thanh cong.\n";
                }
            }

            // Tim doc gia
            else if (x == 2)
            {
                std::string key = input("Nhap CMND: ");
                const Reader* r = readers.find(key);

                if (r != NULL)
                {
                    showReader(*r);
                }
                else
                {
                    std::cout << "Khong tim thay doc gia.\n";
                }
            }

            // Xoa doc gia
            else if (x == 3)
            {
                std::string key = input("CMND can xoa: ");

                if (readers.erase(key))
                {
                    std::cout << "Da xoa doc gia.\n";
                }
                else
                {
                    std::cout << "Khong tim thay doc gia.\n";
                }
            }

            // In danh sach doc gia
            else if (x == 4)
            {
                std::vector<Reader> v = readers.all();

                for (std::size_t i = 0; i < v.size(); ++i)
                {
                    showReader(v[i]);
                }

                std::cout << "Tong: "
                    << v.size()
                    << " doc gia.\n";
            }
            else
            {
                std::cout << "Lua chon khong hop le.\n";
            }
        }

        // =====================================
        // 3. MUON - TRA SACH (TUAN 6)
        // =====================================
        else if (c == 3)
        {
            std::cout << "\n--- MUON - TRA SACH ---\n";
            std::cout << "1. Lap phieu muon\n2. Tra sach va tinh tien phat\n3. Danh sach phieu muon\n";
            int x = number("Chon: ");
            if (x == 1)
            {
                Loan l;
                l.loanId = input("Ma phieu: ");
                l.readerCmnd = input("CMND doc gia: ");
                l.isbn = input("ISBN sach: ");
                l.dueDate = input("Han tra (YYYY-MM-DD): ");
                l.borrowDate = todayDate();
                std::time_t due, today;
                const Book* book = books.find(l.isbn);
                if (l.loanId.empty() || loans.contains(l.loanId) ||
                    readers.find(l.readerCmnd) == NULL || book == NULL ||
                    !parseDate(l.dueDate, due) || !parseDate(todayDate(), today) || due < today)
                    std::cout << "Thong tin khong hop le, ma phieu trung, sach/doc gia khong ton tai hoac han tra khong hop le.\n";
                else if (book->quantity <= 0) std::cout << "Sach da duoc muon het.\n";
                else {
                    int active = 0; bool hasOverdue = false;
                    std::vector<Loan> current = loans.all();
                    for (std::size_t i = 0; i < current.size(); ++i)
                        if (current[i].readerCmnd == l.readerCmnd && !current[i].returned) {
                            ++active;
                            if (overdueDays(current[i].dueDate, todayDate()) > 0) hasOverdue = true;
                        }
                    if (active >= 3) std::cout << "Doc gia da dat gioi han 3 cuon dang muon.\n";
                    else if (hasOverdue) std::cout << "Doc gia con phieu qua han, khong the muon them.\n";
                    else {
                        Book updated = *book; --updated.quantity;
                        books.erase(updated.isbn); books.insert(updated);
                        loans.pushBack(l);
                        Transaction t;
                        t.transactionId = "MUON_" + l.loanId; t.type = "MUON_SACH";
                        t.dateTime = nowText(); t.readerCmnd = l.readerCmnd; t.isbn = l.isbn;
                        t.note = "Muon sach, han tra " + l.dueDate; history.add(t);
                        std::cout << "Lap phieu muon thanh cong.\n";
                    }
                }
            }
            else if (x == 2)
            {
                std::string id = input("Ma phieu muon: ");
                Loan* loan = loans.find(id);
                if (loan == NULL) std::cout << "Khong tim thay phieu.\n";
                else if (loan->returned) std::cout << "Phieu nay da duoc tra truoc do.\n";
                else {
                    loan->returnDate = todayDate();
                    int days = overdueDays(loan->dueDate, loan->returnDate);
                    loan->fineAmount = static_cast<long long>(days) * 5000;
                    loan->returned = true;
                    const Book* book = books.find(loan->isbn);
                    if (book != NULL) {
                        Book updated = *book; ++updated.quantity;
                        books.erase(updated.isbn); books.insert(updated);
                    }
                    Transaction t;
                    t.transactionId = "TRA_" + loan->loanId; t.type = "TRA_SACH";
                    t.dateTime = nowText(); t.readerCmnd = loan->readerCmnd; t.isbn = loan->isbn;
                    t.note = "Tra sach; tre " + std::to_string(days) +
                        " ngay; tien phat " + std::to_string(loan->fineAmount) + " VND";
                    history.add(t);
                    std::cout << "Tra sach thanh cong. So ngay tre: " << days
                              << "; tien phat: " << loan->fineAmount << " VND.\n";
                }
            }
            else if (x == 3) loans.print();
            else std::cout << "Lua chon khong hop le.\n";
        }

        // =====================================
        else if (c == 4)
        {
            history.print();
        }

        // =====================================
        // 5. LUU DU LIEU VAO FILE NHI PHAN
        // =====================================
        else if (c == 5)
        {
            bool a = saveBooksBinary(
                books.all(),
                "data/books.txt"
            );

            bool b = saveReadersBinary(
                readers.all(),
                "data/readers.txt"
            );
            bool d = saveLoansBinary(loans.all(), "data/loans.txt");

            if (a && b && d)
            {
                std::cout << "Luu file thanh cong.\n";
            }
            else
            {
                std::cout << "Loi luu file. Kiem tra thu muc data.\n";
            }
        }

        // =====================================
        // 6. SO SANH HASH VA TIM KIEM TUAN TU
        // =====================================
        else if (c == 6)
        {
            std::string key = input("CMND can tim: ");

            std::vector<Reader> v = readers.all();
            bool found = false;

            // Tim kiem tuan tu
            for (std::size_t i = 0; i < v.size(); ++i)
            {
                if (v[i].cmnd == key)
                {
                    found = true;
                    break;
                }
            }

            // Hien thi ket qua so sanh
            std::cout << "Hash Table: "
                << (readers.find(key) ? "tim thay" : "khong thay")
                << ";\n";

            std::cout << "Tim tuan tu: "
                << (found ? "tim thay" : "khong thay")
                << ".\n";

            std::cout << "Do phuc tap ly thuyet:\n";
            std::cout << "- Hash Table trung binh: O(1)\n";
            std::cout << "- Tim kiem tuan tu: O(n)\n";
        }

        // =====================================
        // 7. DO THI, BFS/DFS VA THONG KE (TUAN 7)
        // =====================================
        else if (c == 7)
        {
            std::cout << "\n--- GOI Y VA THONG KE ---\n";
            std::cout << "1. Goi y sach cung the loai (BFS)\n2. Goi y sach cung the loai (DFS)\n";
            std::cout << "3. Top 10 sach duoc muon nhieu nhat\n4. Top 10 doc gia muon nhieu nhat\n";
            int x = number("Chon: ");
            std::vector<Loan> allLoans = loans.all();
            if (x == 1 || x == 2) {
                std::string isbn = input("Nhap ISBN sach goc: ");
                if (books.find(isbn) == NULL) std::cout << "Khong tim thay sach.\n";
                else {
                    BookGraph graph; graph.build(books.all());
                    std::vector<Book> suggestions = x == 1 ? graph.bfs(isbn) : graph.dfs(isbn);
                    std::cout << "Sach goi y cung the loai:\n";
                    if (suggestions.empty()) std::cout << "Khong co sach phu hop.\n";
                    for (std::size_t i = 0; i < suggestions.size(); ++i) showBook(suggestions[i]);
                }
            }
            else if (x == 3) {
                std::map<std::string, int> counts;
                std::map<std::string, std::string> names;
                std::vector<Book> allBooks = books.all();
                for (std::size_t i = 0; i < allBooks.size(); ++i) names[allBooks[i].isbn] = allBooks[i].title;
                for (std::size_t i = 0; i < allLoans.size(); ++i) ++counts[allLoans[i].isbn];
                showTop10(counts, names, "TOP 10 SACH DUOC MUON NHIEU NHAT");
            }
            else if (x == 4) {
                std::map<std::string, int> counts;
                std::map<std::string, std::string> names;
                std::vector<Reader> allReaders = readers.all();
                for (std::size_t i = 0; i < allReaders.size(); ++i) names[allReaders[i].cmnd] = allReaders[i].fullName;
                for (std::size_t i = 0; i < allLoans.size(); ++i) ++counts[allLoans[i].readerCmnd];
                showTop10(counts, names, "TOP 10 DOC GIA MUON NHIEU NHAT");
            }
            else std::cout << "Lua chon khong hop le.\n";
        }

        // =====================================
        // 0. LUU DU LIEU VA THOAT CHUONG TRINH
        // =====================================
        else if (c == 0)
        {
            bool a = saveBooksBinary(
                books.all(),
                "data/books.txt"
            );

            bool b = saveReadersBinary(
                readers.all(),
                "data/readers.txt"
            );
            bool d = saveLoansBinary(loans.all(), "data/loans.txt");

            if (a && b && d)
            {
                std::cout << "Da luu du lieu.\n";
            }
            else
            {
                std::cout << "Khong the luu du lieu.\n";
            }

            running = false;
        }

        else
        {
            std::cout << "Lua chon khong hop le.\n";
        }
    }

    return 0;
}
