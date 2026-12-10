#ifndef MO_HINH_DU_LIEU_H
#define MO_HINH_DU_LIEU_H
#include <string>

struct Book {
    std::string isbn, title, author, genre;
    int publicationYear;
    int quantity;
    Book() : publicationYear(0), quantity(0) {}
};

struct Reader {
    std::string cmnd, fullName, email, phone, cardType;
};

struct Loan {
    std::string loanId, readerCmnd, isbn, borrowDate, dueDate, returnDate;
    bool returned;
    long long fineAmount;
    Loan() : returned(false), fineAmount(0) {}
};

struct Transaction {
    std::string transactionId, type, dateTime, readerCmnd, isbn, note;
};
#endif
