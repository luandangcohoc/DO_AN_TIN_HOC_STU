#pragma once
// Menu.h - Giao diện console: menu chính + menu con, nhập liệu và hiển thị.
#include "Library.h"

class Menu {
public:
    explicit Menu(Library& lib) : lib_(lib) {}
    void run();

private:
    Library& lib_;

    void bookMenu();
    void readerMenu();
    void loanMenu();
    void statsMenu();
    void suggestMenu();
    void dataMenu();

    // Hàm hỗ trợ nhập
    Book inputBook(const std::string& isbn);
    Reader inputReader(const std::string& cmnd);
    void show(const Result& r);                           // in kết quả xanh/đỏ
};
