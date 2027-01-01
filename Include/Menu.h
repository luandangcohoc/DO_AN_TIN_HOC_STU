#pragma once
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


    Book inputBook(const std::string& isbn);
    Reader inputReader(const std::string& cmnd);
    void show(const Result& r);                         
};
