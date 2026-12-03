#include "Library.h"
#include <algorithm>
#include <iomanip>
#include <iostream>
#include <map>
#include "Utils.h"

Library::Library(const std::string& dataDir) : files_(dataDir) {}

// ======================= LƯU TRỮ =======================
std::string Library::load() {
    std::string warnings;
    try {
        for (const Book& b : files_.loadBooks()) {
            books_.insert(b);
            titleIndex_.insert(b.title, b.isbn);
            trie_.insert(b.title, b.isbn);
            graph_.addBook(b.isbn, b.genre);
        }
    } catch (const std::exception& e) { warnings += std::string("[Sach] ") + e.what() + "\n"; }
    try {
        for (const Reader& r : files_.loadReaders()) readers_.insert(r);
    } catch (const std::exception& e) { warnings += std::string("[Doc gia] ") + e.what() + "\n"; }
    try {
        for (const Loan& l : files_.loadLoans()) {
            loans_.push_back(l);
            if (l.id.size() > 2 && Utils::isDigits(l.id.substr(2)))      // khôi phục bộ đếm mã phiếu
                nextLoanNo_ = std::max(nextLoanNo_, std::stoi(l.id.substr(2)) + 1);
        }
    } catch (const std::exception& e) { warnings += std::string("[Phieu muon] ") + e.what() + "\n"; }
    try {
        for (const Transaction& t : files_.loadHistory()) history_.push_back(t);
    } catch (const std::exception& e) { warnings += std::string("[Lich su] ") + e.what() + "\n"; }
    return warnings;
}

void Library::save() {
    try {
        std::vector<Book> bs;
        books_.inorder([&](const Book& b) { bs.push_back(b); });
        std::vector<Reader> rs;
        readers_.forEach([&](const Reader& r) { rs.push_back(r); });
        std::vector<Loan> ls;
        loans_.forEach([&](const Loan& l) { ls.push_back(l); });
        std::vector<Transaction> ts(history_.begin(), history_.end());
        files_.saveBooks(bs);
        files_.saveReaders(rs);
        files_.saveLoans(ls);
        files_.saveHistory(ts);
    } catch (const std::exception& e) {
        Utils::error(std::string("Loi khi luu du lieu: ") + e.what());
    }
}

std::string Library::backup() {
    save();
    try {
        std::string dir = files_.backup();
        log("Sao luu du lieu vao " + dir);
        return dir;
    } catch (const std::exception& e) {
        return std::string("LOI: ") + e.what();
    }
}

void Library::rebuildGraph() {
    graph_.clear();
    books_.inorder([&](const Book& b) { graph_.addBook(b.isbn, b.genre); });
}

// ======================= SÁCH =======================
std::string Library::validateBook(const Book& b) {
    if (b.isbn.empty() || b.isbn.find(' ') != std::string::npos) return "ISBN khong duoc rong/chua khoang trang.";
    if (b.title.empty()) return "Ten sach khong duoc de trong.";
    if (b.author.empty()) return "Tac gia khong duoc de trong.";
    if (b.genre.empty()) return "The loai khong duoc de trong.";
    if (b.year < 1000 || b.year > Date::today().year + 1) return "Nam xuat ban khong hop le.";
    if (b.quantity < 0 || b.quantity > 100000) return "So luong khong hop le.";
    return "";
}

Result Library::addBookCore(const Book& in) {
    Book b = in;
    std::string err = validateBook(b);
    if (!err.empty()) return {false, err};
    if (books_.find(b.isbn)) return {false, "ISBN " + b.isbn + " da ton tai."};
    b.available = b.quantity;
    books_.insert(b);
    titleIndex_.insert(b.title, b.isbn);
    trie_.insert(b.title, b.isbn);
    graph_.addBook(b.isbn, b.genre);
    return {true, "Da them sach: " + b.title};
}

Result Library::addBook(const Book& b) {
    Result r = addBookCore(b);
    if (r.ok) { log("Them sach " + b.isbn); afterChange(); }
    return r;
}

Result Library::removeBook(const std::string& isbn) {
    const Book* b = books_.find(isbn);
    if (!b) return {false, "Khong tim thay sach co ISBN " + isbn};
    if (b->available != b->quantity) return {false, "Sach dang duoc muon, khong the xoa."};
    std::string title = b->title;
    books_.remove(isbn);
    titleIndex_.remove(title, isbn);
    trie_.remove(title, isbn);
    rebuildGraph();
    log("Xoa sach " + isbn);
    afterChange();
    return {true, "Da xoa sach: " + title};
}

Result Library::updateBook(const Book& in) {
    Book* cur = books_.find(in.isbn);
    if (!cur) return {false, "Khong tim thay sach co ISBN " + in.isbn};
    std::string err = validateBook(in);
    if (!err.empty()) return {false, err};
    int borrowed = cur->quantity - cur->available;
    if (in.quantity < borrowed)
        return {false, "So luong moi nho hon so sach dang cho muon (" + std::to_string(borrowed) + ")."};
    if (cur->title != in.title) {                         // đổi tên -> cập nhật BST và Trie
        titleIndex_.remove(cur->title, cur->isbn);
        trie_.remove(cur->title, cur->isbn);
        titleIndex_.insert(in.title, in.isbn);
        trie_.insert(in.title, in.isbn);
    }
    bool genreChanged = cur->genre != in.genre;
    cur->title = in.title;
    cur->author = in.author;
    cur->genre = in.genre;
    cur->year = in.year;
    cur->quantity = in.quantity;
    cur->available = in.quantity - borrowed;
    if (genreChanged) rebuildGraph();
    log("Sua sach " + in.isbn);
    afterChange();
    return {true, "Da cap nhat sach: " + in.title};
}

void Library::printBook(const Book& b, std::ostream& os) const {
    os << std::left << std::setw(16) << b.isbn << std::setw(34) << Utils::cut(b.title, 32)
       << std::setw(22) << Utils::cut(b.author, 20) << std::setw(12) << Utils::cut(b.genre, 11)
       << std::setw(6) << b.year << std::setw(5) << b.quantity << b.available << "\n";
}

static void bookHeader(std::ostream& os) {
    os << std::left << std::setw(16) << "ISBN" << std::setw(34) << "Ten sach" << std::setw(22) << "Tac gia"
       << std::setw(12) << "The loai" << std::setw(6) << "Nam" << std::setw(5) << "SL" << "Con\n"
       << std::string(100, '-') << "\n";
}

void Library::printBooksByIsbn(std::ostream& os) const {
    bookHeader(os);
    books_.inorder([&](const Book& b) { printBook(b, os); });
    os << "Tong: " << books_.size() << " dau sach (chieu cao cay AVL = " << books_.height() << ")\n";
}

void Library::printBooksByTitle(std::ostream& os) const {
    bookHeader(os);
    titleIndex_.inorder([&](const std::string& isbn) {
        if (const Book* b = books_.find(isbn)) printBook(*b, os);
    });
    os << "Tong: " << titleIndex_.size() << " dau sach (chieu cao cay BST = " << titleIndex_.height() << ")\n";
}

std::vector<std::string> Library::searchPrefix(const std::string& prefix, size_t maxResults) const {
    return trie_.autocomplete(prefix, maxResults);
}

Result Library::importBooks(const std::string& path) {
    try {
        int bad = 0;
        std::vector<Book> v = FileManager::importBooksText(path, bad);
        int added = 0, dup = 0;
        for (const Book& b : v) {
            Result r = addBookCore(b);
            if (r.ok) ++added; else ++dup;
        }
        log("Import sach tu " + path);
        afterChange();
        return {true, "Them moi " + std::to_string(added) + " sach, bo qua " + std::to_string(dup) +
                          " (trung/khong hop le), " + std::to_string(bad) + " dong sai dinh dang."};
    } catch (const std::exception& e) {
        return {false, e.what()};
    }
}

Result Library::exportBooks(const std::string& path) const {
    try {
        std::vector<Book> v;
        books_.inorder([&](const Book& b) { v.push_back(b); });
        FileManager::exportBooksText(path, v);
        return {true, "Da xuat " + std::to_string(v.size()) + " sach ra " + path};
    } catch (const std::exception& e) {
        return {false, e.what()};
    }
}

Result Library::exportBooksCsv(const std::string& path) const {
    try {
        std::vector<Book> v;
        books_.inorder([&](const Book& b) { v.push_back(b); });
        FileManager::exportBooksCsv(path, v);
        return {true, "Da xuat CSV " + std::to_string(v.size()) + " sach ra " + path};
    } catch (const std::exception& e) {
        return {false, e.what()};
    }
}

// ======================= ĐỘC GIẢ =======================
std::string Library::validateReader(const Reader& r) {
    if (!Utils::isValidCmnd(r.cmnd)) return "CMND/CCCD phai gom 9 hoac 12 chu so.";
    if (r.name.empty()) return "Ho ten khong duoc de trong.";
    if (!Utils::isValidEmail(r.email)) return "Email khong hop le.";
    if (!Utils::isValidPhone(r.phone)) return "So dien thoai phai gom 9-11 chu so.";
    if (r.cardType < 1 || r.cardType > 3) return "Loai the khong hop le (1-3).";
    return "";
}

Result Library::addReader(const Reader& r) {
    std::string err = validateReader(r);
    if (!err.empty()) return {false, err};
    if (!readers_.insert(r)) return {false, "CMND " + r.cmnd + " da ton tai."};
    log("Them doc gia " + r.cmnd);
    afterChange();
    return {true, "Da them doc gia: " + r.name};
}

Result Library::removeReader(const std::string& cmnd) {
    if (!readers_.find(cmnd)) return {false, "Khong tim thay doc gia co CMND " + cmnd};
    bool active = false;
    loans_.forEach([&](const Loan& l) { if (l.cmnd == cmnd && !l.returned) active = true; });
    if (active) return {false, "Doc gia con sach chua tra, khong the xoa."};
    readers_.remove(cmnd);
    log("Xoa doc gia " + cmnd);
    afterChange();
    return {true, "Da xoa doc gia " + cmnd};
}

Result Library::updateReader(const Reader& r) {
    Reader* cur = readers_.find(r.cmnd);
    if (!cur) return {false, "Khong tim thay doc gia co CMND " + r.cmnd};
    std::string err = validateReader(r);
    if (!err.empty()) return {false, err};
    *cur = r;
    log("Sua doc gia " + r.cmnd);
    afterChange();
    return {true, "Da cap nhat doc gia: " + r.name};
}

void Library::printReaders(std::ostream& os) const {
    os << std::left << std::setw(15) << "CMND" << std::setw(26) << "Ho ten" << std::setw(30) << "Email"
       << std::setw(14) << "SDT" << "Loai the\n" << std::string(100, '-') << "\n";
    std::vector<Reader> v;
    readers_.forEach([&](const Reader& r) { v.push_back(r); });
    std::sort(v.begin(), v.end(), [](const Reader& a, const Reader& b) { return a.cmnd < b.cmnd; });
    for (const Reader& r : v)
        os << std::left << std::setw(15) << r.cmnd << std::setw(26) << Utils::cut(r.name, 24) << std::setw(30)
           << Utils::cut(r.email, 28) << std::setw(14) << r.phone << Reader::cardName(r.cardType) << "\n";
    os << "Tong: " << v.size() << " doc gia (" << readers_.bucketCount() << " bucket, chuoi dai nhat = "
       << readers_.maxChainLength() << ")\n";
}

void Library::printReaderStatsByCard(std::ostream& os) const {
    int cnt[4] = {0, 0, 0, 0};
    readers_.forEach([&](const Reader& r) { if (r.cardType >= 1 && r.cardType <= 3) ++cnt[r.cardType]; });
    os << "Thong ke doc gia theo loai the:\n";
    for (int t = 1; t <= 3; ++t)
        os << "  " << std::left << std::setw(12) << Reader::cardName(t) << ": " << cnt[t] << "\n";
    os << "  Tong        : " << readers_.size() << "\n";
}

// ======================= MƯỢN - TRẢ =======================
Result Library::borrow(const std::string& cmnd, const std::string& isbn, const Date& borrowDate, int days,
                       std::string* outLoanId) {
    const Reader* r = readers_.find(cmnd);
    if (!r) return {false, "Khong tim thay doc gia co CMND " + cmnd};
    Book* b = books_.find(isbn);
    if (!b) return {false, "Khong tim thay sach co ISBN " + isbn};
    if (days < 1 || days > 60) return {false, "So ngay muon phai tu 1 den 60."};

    int active = 0;
    bool overdue = false, sameBook = false;
    loans_.forEach([&](const Loan& l) {
        if (l.cmnd != cmnd || l.returned) return;
        ++active;
        if (l.dueDate.toDays() < borrowDate.toDays()) overdue = true;   // có phiếu quá hạn chưa trả
        if (l.isbn == isbn) sameBook = true;
    });
    if (overdue) return {false, "Doc gia dang co sach QUA HAN chua tra, khong duoc muon them."};
    if (active >= Reader::maxLoans(r->cardType))
        return {false, "Vuot so luong cho phep (" + std::to_string(Reader::maxLoans(r->cardType)) +
                           " cuon cho the " + Reader::cardName(r->cardType) + ")."};
    if (sameBook) return {false, "Doc gia dang muon cuon sach nay roi."};
    if (b->available <= 0) return {false, "Sach da het (tat ca ban deu dang duoc muon)."};

    Loan l;
    char id[16];
    std::snprintf(id, sizeof id, "PM%04d", nextLoanNo_++);
    l.id = id;
    l.cmnd = cmnd;
    l.isbn = isbn;
    l.borrowDate = borrowDate;
    l.dueDate = borrowDate.addDays(days);
    loans_.push_back(l);
    --b->available;

    Transaction t;
    t.type = Transaction::BORROW;
    t.loanId = l.id; t.cmnd = cmnd; t.isbn = isbn; t.date = borrowDate;
    history_.push_back(t);
    log("Muon " + l.id + " (" + cmnd + ", " + isbn + ")");
    afterChange();
    if (outLoanId) *outLoanId = l.id;
    return {true, "Lap phieu " + l.id + " thanh cong. Han tra: " + l.dueDate.toString()};
}

Result Library::returnBook(const std::string& loanId, const Date& returnDate, long* outFine) {
    Loan* l = loans_.find(loanId);
    if (!l) return {false, "Khong tim thay phieu " + loanId};
    if (l->returned) return {false, "Phieu " + loanId + " da tra truoc do."};
    if (returnDate.toDays() < l->borrowDate.toDays()) return {false, "Ngay tra khong the truoc ngay muon."};

    long late = std::max<long>(0, daysBetween(l->dueDate, returnDate));
    l->returned = true;
    l->returnDate = returnDate;
    l->fine = late * FINE_PER_DAY;
    if (Book* b = books_.find(l->isbn)) ++b->available;

    Transaction t;
    t.type = Transaction::RETURN;
    t.loanId = l->id; t.cmnd = l->cmnd; t.isbn = l->isbn; t.date = returnDate; t.amount = l->fine;
    history_.push_back(t);
    log("Tra " + l->id + ", phat " + std::to_string(l->fine));
    afterChange();
    if (outFine) *outFine = l->fine;
    std::string msg = "Tra sach thanh cong.";
    if (late > 0) msg += " Tre " + std::to_string(late) + " ngay, tien phat: " + Utils::money(l->fine) + " VND.";
    return {true, msg};
}

void Library::printLoans(bool onlyActive, std::ostream& os) const {
    os << std::left << std::setw(9) << "Ma phieu" << std::setw(15) << "CMND" << std::setw(16) << "ISBN"
       << std::setw(12) << "Ngay muon" << std::setw(12) << "Han tra" << std::setw(12) << "Ngay tra"
       << std::setw(12) << "Trang thai" << "Phat (VND)\n" << std::string(100, '-') << "\n";
    Date today = Date::today();
    int n = 0;
    loans_.forEach([&](const Loan& l) {
        if (onlyActive && l.returned) return;
        ++n;
        std::string status = l.returned ? "Da tra" : (l.dueDate.toDays() < today.toDays() ? "QUA HAN" : "Dang muon");
        long fine = l.fine;
        if (!l.returned && l.dueDate.toDays() < today.toDays())
            fine = daysBetween(l.dueDate, today) * FINE_PER_DAY;   // tạm tính đến hôm nay
        os << std::left << std::setw(9) << l.id << std::setw(15) << l.cmnd << std::setw(16) << l.isbn
           << std::setw(12) << l.borrowDate.toString() << std::setw(12) << l.dueDate.toString() << std::setw(12)
           << l.returnDate.toString() << std::setw(12) << status << Utils::money(fine) << "\n";
    });
    os << "Tong: " << n << " phieu\n";
}

void Library::printHistory(size_t lastN, std::ostream& os) const {
    size_t total = history_.size();
    size_t from = total > lastN ? total - lastN : 0;
    os << std::left << std::setw(6) << "STT" << std::setw(8) << "Loai" << std::setw(9) << "Phieu" << std::setw(15)
       << "CMND" << std::setw(16) << "ISBN" << std::setw(12) << "Ngay" << "Tien phat\n" << std::string(100, '-') << "\n";
    for (size_t i = from; i < total; ++i) {
        const Transaction& t = history_[i];
        os << std::left << std::setw(6) << (i + 1) << std::setw(8) << (t.type == Transaction::BORROW ? "MUON" : "TRA")
           << std::setw(9) << t.loanId << std::setw(15) << t.cmnd << std::setw(16) << t.isbn << std::setw(12)
           << t.date.toString() << Utils::money(t.amount) << "\n";
    }
    os << "Hien thi " << (total - from) << "/" << total << " giao dich\n";
}

// ======================= GỢI Ý =======================
void Library::suggestSameGenre(const std::string& isbn, size_t maxResults, bool useBfs, std::ostream& os) const {
    const Book* src = books_.find(isbn);
    if (!src) { os << "Khong tim thay sach " << isbn << "\n"; return; }
    std::vector<std::string> ids = useBfs ? graph_.bfs(isbn, maxResults) : graph_.dfs(isbn, maxResults);
    os << "Sach cung the loai '" << src->genre << "' voi '" << src->title << "' (" << (useBfs ? "BFS" : "DFS") << "):\n";
    bookHeader(os);
    for (const std::string& id : ids)
        if (const Book* b = books_.find(id)) printBook(*b, os);
    if (ids.empty()) os << "(khong co sach nao khac cung the loai)\n";
}

// "Ai mượn sách này cũng mượn ...": đếm các sách khác được cùng những độc giả đó mượn.
void Library::suggestRelated(const std::string& isbn, size_t maxResults, std::ostream& os) const {
    const Book* src = books_.find(isbn);
    if (!src) { os << "Khong tim thay sach " << isbn << "\n"; return; }
    std::map<std::string, bool> readersOfBook;
    for (const Transaction& t : history_)
        if (t.type == Transaction::BORROW && t.isbn == isbn) readersOfBook[t.cmnd] = true;
    std::map<std::string, int> freq;
    for (const Transaction& t : history_)
        if (t.type == Transaction::BORROW && t.isbn != isbn && readersOfBook.count(t.cmnd)) ++freq[t.isbn];
    std::vector<std::pair<std::string, int>> v(freq.begin(), freq.end());
    std::sort(v.begin(), v.end(), [](const auto& a, const auto& b) { return a.second != b.second ? a.second > b.second : a.first < b.first; });
    os << "Sach lien quan den '" << src->title << "' (dua tren lich su muon):\n";
    int shown = 0;
    for (const auto& p : v) {
        if (shown >= static_cast<int>(maxResults)) break;
        if (const Book* b = books_.find(p.first)) {
            os << "  - " << std::left << std::setw(34) << Utils::cut(b->title, 32) << " (" << p.second << " luot muon chung)\n";
            ++shown;
        }
    }
    if (shown == 0) os << "  (chua du du lieu lich su de goi y)\n";
}

// ======================= DỮ LIỆU MẪU =======================
Result Library::seedSampleData() {
    if (books_.size() > 0 || readers_.size() > 0) return {false, "Chi nap du lieu mau khi thu vien dang trong."};
    static const char* genres[10] = {"Lap trinh", "Khoa hoc", "Van hoc", "Lich su", "Kinh te",
                                     "Tam ly", "Ngoai ngu", "Thieu nhi", "Ky nang", "Nghe thuat"};
    static const char* titles[50] = {
        "Lap trinh C++ can ban", "Cau truc du lieu va giai thuat", "Lap trinh huong doi tuong", "Co so du lieu", "Mang may tinh",
        "Vat ly dai cuong", "Hoa hoc huu co", "Sinh hoc phan tu", "Thien van hoc", "Toan roi rac",
        "Truyen Kieu", "So do", "Chi Pheo", "Tat den", "Lao Hac",
        "Dai Viet su ky toan thu", "Viet Nam su luoc", "Lich su the gioi", "Chien tranh Viet Nam", "Lich su van minh",
        "Kinh te vi mo", "Nguyen ly marketing", "Quan tri hoc", "Tai chinh ca nhan", "Khoi nghiep tinh gon",
        "Tam ly hoc dai cuong", "Dac nhan tam", "Hieu ve trai tim", "Tu duy nhanh va cham", "Tam ly xa hoi",
        "Tieng Anh co ban", "Ngu phap tieng Anh", "Tu vung IELTS", "Tieng Nhat so cap", "Tieng Han giao tiep",
        "De Men phieu luu ky", "Doraemon tap 1", "Hoang tu be", "Truyen co tich", "Tuoi tho du doi",
        "7 thoi quen hieu qua", "Quan ly thoi gian", "Ky nang thuyet trinh", "Ky nang giao tiep", "Tu duy phan bien",
        "Lich su my thuat", "Am nhac can ban", "Nhiep anh co ban", "Thiet ke do hoa", "Dien anh va doi song"};
    static const char* authors[10] = {"Nguyen Van An", "Tran Thi Binh", "Le Hoang Cuong", "Pham Minh Duc", "Vo Thanh Hai",
                                      "Dang Quoc Khanh", "Bui Thu Lan", "Do Huu Nghia", "Ngo Bao Chau", "Ly Thi Mai"};
    for (int i = 0; i < 50; ++i) {
        Book b;
        b.isbn = "978-604-" + std::to_string(1000 + i);
        b.title = titles[i];
        b.author = authors[(i * 7) % 10];
        b.genre = genres[i / 5];
        b.year = 2000 + (i * 3) % 25;
        b.quantity = 3 + i % 4;
        addBookCore(b);
    }
    static const char* names[20] = {"Nguyen Minh Anh", "Tran Quoc Bao", "Le Thi Cam", "Pham Van Dung", "Hoang Gia Han",
                                    "Vu Duc Huy", "Dang Thi Khanh", "Bui Quang Linh", "Do Thi My", "Ngo Van Nam",
                                    "Duong Thi Oanh", "Ly Hoang Phuc", "Phan Thi Quyen", "Truong Van Son", "Ha Thi Thao",
                                    "Dinh Quoc Tuan", "Lam Thi Uyen", "Mai Van Vinh", "Ta Thi Xuan", "Cao Hai Yen"};
    for (int i = 0; i < 20; ++i) {
        Reader r;
        r.cmnd = "0792000000" + std::to_string(10 + i);
        r.name = names[i];
        r.email = "docgia" + std::to_string(i + 1) + "@example.com";
        r.phone = "0901000" + std::to_string(100 + i);
        r.cardType = i % 3 + 1;
        readers_.insert(r);
    }
    // 30 phiếu mượn trong 90 ngày gần nhất; phiếu k >= 22 (chẵn) để chưa trả -> có sách quá hạn để demo phạt.
    Date today = Date::today();
    for (int k = 0; k < 30; ++k) {
        int daysAgo = 90 - 3 * k;
        Date bd = today.addDays(-daysAgo);
        std::string cmnd = "0792000000" + std::to_string(10 + (k * 7) % 20);
        std::string isbn = "978-604-" + std::to_string(1000 + (k * 7) % 25);
        std::string id;
        Result r = borrow(cmnd, isbn, bd, 14, &id);
        if (!r.ok) continue;
        bool keepOpen = (k >= 22 && k % 2 == 0);
        if (!keepOpen) returnBook(id, bd.addDays(std::min((k % 5) * 4 + 2, daysAgo)));
    }
    log("Nap du lieu mau");
    afterChange();
    return {true, "Da nap " + std::to_string(books_.size()) + " sach, " + std::to_string(readers_.size()) +
                      " doc gia, " + std::to_string(loans_.size()) + " phieu muon."};
}
