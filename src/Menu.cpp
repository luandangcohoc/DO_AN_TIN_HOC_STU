#include "Menu.h"
#include <iostream>
#include "Benchmark.h"
#include "Statistics.h"
#include "Utils.h"

using namespace Utils;

void Menu::show(const Result& r) {
    if (r.ok) ok(r.msg);
    else error(r.msg);
}

// ===================== MENU CHÍNH =====================
void Menu::run() {
    for (;;) {
        clearScreen();
        title("QUAN LY THU VIEN  |  " + std::to_string(lib_.bookCount()) + " sach, " +
              std::to_string(lib_.readerCount()) + " doc gia, " + std::to_string(lib_.loanCount()) + " phieu muon");
        std::cout << "  1. Quan ly sach\n  2. Quan ly doc gia\n  3. Muon - Tra sach\n  4. Thong ke - Bao cao\n"
                     "  0. Thoat\n";
        /*5. Goi y & Tim kiem nang cao\n  6. Du lieu(sao luu, import / export, mau, benchmark)\n*/
        line();
        switch (readInt("Chon: ", 0, 4)) {
            case 1: bookMenu(); break;
            case 2: readerMenu(); break;
            case 3: loanMenu(); break;
            case 4: statsMenu(); break;
            /*case 5: suggestMenu(); break;
            case 6: dataMenu(); break;*/
            case 0:
                lib_.save();
                ok("Da luu du lieu. Tam biet!");
                return;
        }
    }
}

// ===================== SÁCH =====================
Book Menu::inputBook(const std::string& isbn) {
    Book b;
    b.isbn = isbn;
    b.title = readLine("Ten sach: ");
    b.author = readLine("Tac gia: ");
    b.genre = readLine("The loai: ");
    b.year = readInt("Nam xuat ban: ", 1000, Date::today().year + 1);
    b.quantity = readInt("So luong: ", 0, 100000);
    return b;
}

void Menu::bookMenu() {
    for (;;) {
        clearScreen();
        title("QUAN LY SACH");
        std::cout << "  1. Them sach\n  2. Xoa sach\n  3. Sua sach\n  4. Tim theo ISBN\n"
                     "  5. In danh muc theo ISBN (AVL)\n  6. In danh muc theo ten (BST)\n"
                     "  0. Quay lai\n";
        line();
        int c = readInt("Chon: ", 0, 6);
        if (c == 0) return;
        std::cout << "\n";
        if (c == 1) {
            show(lib_.addBook(inputBook(readLine("ISBN: "))));
        } else if (c == 2) {
            std::string isbn = readLine("ISBN can xoa: ");
            if (const Book* b = lib_.findBook(isbn)) {
                lib_.printBook(*b, std::cout);
                if (confirm("Xac nhan xoa")) show(lib_.removeBook(isbn));
            } else error("Khong tim thay sach.");
        } else if (c == 3) {
            std::string isbn = readLine("ISBN can sua: ");
            const Book* cur = lib_.findBook(isbn);
            if (!cur) { error("Khong tim thay sach."); }
            else {
                std::cout << "Thong tin hien tai: " << cur->title << " | " << cur->author << " | " << cur->genre
                          << " | " << cur->year << " | SL " << cur->quantity << "\n(De trong de giu nguyen)\n";
                Book b = *cur;
                std::string s;
                if (!(s = readLine("Ten sach moi: ", true)).empty()) b.title = s;
                if (!(s = readLine("Tac gia moi: ", true)).empty()) b.author = s;
                if (!(s = readLine("The loai moi: ", true)).empty()) b.genre = s;
                if (!(s = readLine("Nam XB moi: ", true)).empty() && isDigits(s)) b.year = std::stoi(s);
                if (!(s = readLine("So luong moi: ", true)).empty() && isDigits(s)) b.quantity = std::stoi(s);
                show(lib_.updateBook(b));
            }
        } else if (c == 4) {
            if (const Book* b = lib_.findBook(readLine("ISBN: "))) {
                std::cout << "ISBN: " << b->isbn << "\nTen: " << b->title << "\nTac gia: " << b->author
                          << "\nThe loai: " << b->genre << "\nNam XB: " << b->year << "\nSo luong: " << b->quantity
                          << " (con " << b->available << ")\n";
            } else error("Khong tim thay sach.");
        } else if (c == 5) {
            lib_.printBooksByIsbn(std::cout);
        } else if (c == 6) {
            lib_.printBooksByTitle(std::cout);
        }
        pause();
    }
}

// ===================== ĐỘC GIẢ =====================
Reader Menu::inputReader(const std::string& cmnd) {
    Reader r;
    r.cmnd = cmnd;
    r.name = readLine("Ho ten: ");
    r.email = readLine("Email: ");
    r.phone = readLine("So dien thoai: ");
    r.cardType = readInt("Loai the (1=Sinh vien, 2=Giang vien, 3=Khach): ", 1, 3);
    return r;
}

void Menu::readerMenu() {
    for (;;) {
        clearScreen();
        title("QUAN LY DOC GIA");
        std::cout << "  1. Them doc gia\n  2. Xoa doc gia\n  3. Sua doc gia\n  4. Tim theo CMND\n"
                     "  5. In danh sach doc gia\n  6. Thong ke theo loai the\n  0. Quay lai\n";
        line();
        int c = readInt("Chon: ", 0, 6);
        if (c == 0) return;
        std::cout << "\n";
        if (c == 1) {
            show(lib_.addReader(inputReader(readLine("CMND/CCCD: "))));
        } else if (c == 2) {
            show(lib_.removeReader(readLine("CMND can xoa: ")));
        } else if (c == 3) {
            std::string cmnd = readLine("CMND can sua: ");
            if (!lib_.findReader(cmnd)) error("Khong tim thay doc gia.");
            else show(lib_.updateReader(inputReader(cmnd)));
        } else if (c == 4) {
            if (const Reader* r = lib_.findReader(readLine("CMND: ")))
                std::cout << "CMND: " << r->cmnd << "\nHo ten: " << r->name << "\nEmail: " << r->email
                          << "\nSDT: " << r->phone << "\nLoai the: " << Reader::cardName(r->cardType)
                          << " (muon toi da " << Reader::maxLoans(r->cardType) << " cuon)\n";
            else error("Khong tim thay doc gia.");
        } else if (c == 5) {
            lib_.printReaders(std::cout);
        } else if (c == 6) {
            lib_.printReaderStatsByCard(std::cout);
        }
        pause();
    }
}

// ===================== MƯỢN - TRẢ =====================
void Menu::loanMenu() {
    for (;;) {
        clearScreen();
        title("MUON - TRA SACH (phat " + money(Library::FINE_PER_DAY) + " VND/ngay tre)");
        std::cout << "  1. Lap phieu muon\n  2. Tra sach\n  3. Danh sach phieu dang muon\n"
                     "  4. Tat ca phieu muon\n  5. Lich su giao dich (30 gan nhat)\n  0. Quay lai\n";
        line();
        int c = readInt("Chon: ", 0, 5);
        if (c == 0) return;
        std::cout << "\n";
        if (c == 1) {
            std::string cmnd = readLine("CMND doc gia: ");
            std::string isbn = readLine("ISBN sach: ");
            Date d = readDate("Ngay muon (Enter = hom nay): ");
            int days = readInt("So ngay muon (1-60): ", 1, 60);
            show(lib_.borrow(cmnd, isbn, d, days));
        } else if (c == 2) {
            std::string id = readLine("Ma phieu: ");
            Date d = readDate("Ngay tra (Enter = hom nay): ");
            show(lib_.returnBook(id, d));
        } else if (c == 3) {
            lib_.printLoans(true, std::cout);
        } else if (c == 4) {
            lib_.printLoans(false, std::cout);
        } else if (c == 5) {
            lib_.printHistory(30, std::cout);
        }
        pause();
    }
}

// ===================== THỐNG KÊ =====================
void Menu::statsMenu() {
    for (;;) {
        clearScreen();
        title("THONG KE - BAO CAO");
        std::cout << "  1. Luot muon theo thang\n  2. Luot muon theo the loai\n  3. Luot muon theo doc gia\n"
                     "  4. Top 10 sach muon nhieu nhat\n  5. Top 10 doc gia muon nhieu nhat\n"
                     "  6. Xuat bao cao ra file\n  0. Quay lai\n";
        line();
        int c = readInt("Chon: ", 0, 6);
        if (c == 0) return;
        std::cout << "\n";
        switch (c) {
            case 1: Stats::monthly(lib_, std::cout); break;
            case 2: Stats::byGenre(lib_, std::cout); break;
            case 3: Stats::byReader(lib_, std::cout); break;
            case 4: Stats::topBooks(lib_, std::cout); break;
            case 5: Stats::topReaders(lib_, std::cout); break;
            case 6: {
                std::string path = readLine("Ten file (Enter = bao_cao.txt): ", true);
                if (path.empty()) path = "bao_cao.txt";
                if (Stats::exportReport(lib_, path)) ok("Da xuat bao cao ra " + path);
                else error("Khong ghi duoc file " + path);
                break;
            }
        }
        pause();
    }
}

// ===================== GỢI Ý =====================
void Menu::suggestMenu() {
    for (;;) {
        clearScreen();
        title("GOI Y & TIM KIEM NANG CAO");
        std::cout << "  1. Tim sach theo tien to ten (Trie - autocomplete)\n"
                     "  2. Goi y sach cung the loai (do thi - BFS)\n"
                     "  3. Goi y sach cung the loai (do thi - DFS)\n"
                     "  4. Sach lien quan dua tren lich su muon\n  0. Quay lai\n";
        line();
        int c = readInt("Chon: ", 0, 4);
        if (c == 0) return;
        std::cout << "\n";
        if (c == 1) {
            std::string p = readLine("Nhap tien to ten sach: ");
            auto ids = lib_.searchPrefix(p, 10);
            if (ids.empty()) error("Khong co sach nao bat dau bang '" + p + "'.");
            for (const auto& id : ids)
                if (const Book* b = lib_.findBook(id)) std::cout << "  - " << b->title << "  [" << b->isbn << "]\n";
        } else if (c == 2 || c == 3) {
            lib_.suggestSameGenre(readLine("ISBN sach goc: "), 5, c == 2, std::cout);
        } else if (c == 4) {
            lib_.suggestRelated(readLine("ISBN sach goc: "), 5, std::cout);
        }
        pause();
    }
}

// ===================== DỮ LIỆU =====================
void Menu::dataMenu() {
    for (;;) {
        clearScreen();
        title("QUAN LY DU LIEU");
        std::cout << "  1. Sao luu du lieu theo ngay\n  2. Nap du lieu mau (50 sach, 20 doc gia, 30 phieu)\n"
                     "  3. Import danh muc sach tu file .txt\n  4. Export danh muc sach ra file .txt\n"
                     "  5. Export danh muc sach ra file .csv\n  6. Benchmark (AVL/BST, Hash, Trie)\n"
                     "  7. Luu du lieu ngay\n  0. Quay lai\n";
        line();
        int c = readInt("Chon: ", 0, 7);
        if (c == 0) return;
        std::cout << "\n";
        if (c == 1) {
            std::string d = lib_.backup();
            if (d.rfind("LOI", 0) == 0) error(d); else ok("Da sao luu vao: " + d);
        } else if (c == 2) {
            show(lib_.seedSampleData());
        } else if (c == 3) {
            show(lib_.importBooks(readLine("Duong dan file (ISBN|Ten|TacGia|TheLoai|Nam|SL): ")));
        } else if (c == 4) {
            std::string p = readLine("File xuat (Enter = data/sach_export.txt): ", true);
            show(lib_.exportBooks(p.empty() ? "data/sach_export.txt" : p));
        } else if (c == 5) {
            std::string p = readLine("File xuat (Enter = data/sach_export.csv): ", true);
            show(lib_.exportBooksCsv(p.empty() ? "data/sach_export.csv" : p));
        } else if (c == 6) {
            Benchmark::run(std::cout);
        } else if (c == 7) {
            lib_.save();
            ok("Da luu du lieu.");
        }
        pause();
    }
}
