#pragma once
// Models.h - Các struct dữ liệu của hệ thống: Sách, Độc giả, Phiếu mượn, Giao dịch.
#include <string>
#include "Date.h"

// ---- Sách ----
struct Book {
    std::string isbn;      // khóa chính (AVL)
    std::string title;
    std::string author;
    std::string genre;     // thể loại
    int year = 0;          // năm xuất bản
    int quantity = 0;      // tổng số bản sách của thư viện
    int available = 0;     // số bản đang còn trên kệ (quantity - đang cho mượn)
};

// ---- Độc giả ----
struct Reader {
    std::string cmnd;      // khóa chính (Hash Table)
    std::string name;
    std::string email;
    std::string phone;
    int cardType = 1;      // 1 = Sinh vien, 2 = Giang vien, 3 = Khach

    static int maxLoans(int cardType) {          // số sách tối đa được mượn cùng lúc
        switch (cardType) {
            case 1: return 3;
            case 2: return 5;
            default: return 2;
        }
    }
    static const char* cardName(int cardType) {
        switch (cardType) {
            case 1: return "Sinh vien";
            case 2: return "Giang vien";
            default: return "Khach";
        }
    }
};

// ---- Phiếu mượn (lưu trong danh sách liên kết đơn) ----
struct Loan {
    std::string id;        // PM0001, PM0002, ...
    std::string cmnd;
    std::string isbn;
    Date borrowDate;
    Date dueDate;          // ngày hẹn trả
    Date returnDate;       // rỗng nếu chưa trả
    bool returned = false;
    long fine = 0;         // tiền phạt (VND), tính khi trả
};

// ---- Giao dịch (lưu trong mảng động) ----
struct Transaction {
    enum Type { BORROW = 1, RETURN = 2 };
    int type = BORROW;
    std::string loanId;
    std::string cmnd;
    std::string isbn;
    Date date;
    long amount = 0;       // tiền phạt nếu là RETURN
};
