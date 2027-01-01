#pragma once
#include <string>
#include "Date.h"


struct Book {
    std::string isbn;  
    std::string title;
    std::string author;
    std::string genre;
    int year = 0;         
    int quantity = 0;     
    int available = 0;  
};


struct Reader {
    std::string cmnd;    
    std::string name;
    std::string email;
    std::string phone;
    int cardType = 1;    

    static int maxLoans(int cardType) {   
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


struct Loan {
    std::string id;      
    std::string cmnd;
    std::string isbn;
    Date borrowDate;
    Date dueDate;       
    Date returnDate;   
    bool returned = false;
    long fine = 0;       
};


struct Transaction {
    enum Type { BORROW = 1, RETURN = 2 };
    int type = BORROW;
    std::string loanId;
    std::string cmnd;
    std::string isbn;
    Date date;
    long amount = 0;       // tiền phạt nếu là RETURN
};
