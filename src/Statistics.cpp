#include "Statistics.h"
#include <algorithm>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <map>
#include <vector>
#include "Utils.h"

namespace {
using Counter = std::map<std::string, int>;

// Đếm số lượt MƯỢN, gom theo khóa do keyOf(transaction) trả về.
template <typename KeyFn>
Counter countBorrows(const Library& lib, KeyFn keyOf) {
    Counter c;
    for (const Transaction& t : lib.history())
        if (t.type == Transaction::BORROW) ++c[keyOf(t)];
    return c;
}

std::vector<std::pair<std::string, int>> sortedDesc(const Counter& c) {
    std::vector<std::pair<std::string, int>> v(c.begin(), c.end());
    std::sort(v.begin(), v.end(), [](const auto& a, const auto& b) {
        return a.second != b.second ? a.second > b.second : a.first < b.first;
    });
    return v;
}

std::string bookTitle(const Library& lib, const std::string& isbn) {
    const Book* b = lib.findBook(isbn);
    return b ? b->title : "(da xoa)";
}
std::string readerName(const Library& lib, const std::string& cmnd) {
    const Reader* r = lib.findReader(cmnd);
    return r ? r->name : "(da xoa)";
}
}  // namespace

namespace Stats {

void monthly(const Library& lib, std::ostream& os) {
    os << "THONG KE LUOT MUON THEO THANG\n";
    Counter c = countBorrows(lib, [](const Transaction& t) { return t.date.monthKey(); });
    for (const auto& p : c) os << "  " << p.first << " : " << std::setw(4) << p.second << " " << std::string(p.second, '*') << "\n";
    if (c.empty()) os << "  (chua co du lieu)\n";
}

void byGenre(const Library& lib, std::ostream& os) {
    os << "THONG KE LUOT MUON THEO THE LOAI\n";
    Counter c = countBorrows(lib, [&](const Transaction& t) {
        const Book* b = lib.findBook(t.isbn);
        return b ? b->genre : std::string("(da xoa)");
    });
    for (const auto& p : sortedDesc(c)) os << "  " << std::left << std::setw(14) << p.first << ": " << p.second << "\n";
    if (c.empty()) os << "  (chua co du lieu)\n";
}

void byReader(const Library& lib, std::ostream& os) {
    os << "THONG KE LUOT MUON THEO DOC GIA\n";
    Counter c = countBorrows(lib, [](const Transaction& t) { return t.cmnd; });
    for (const auto& p : sortedDesc(c))
        os << "  " << std::left << std::setw(14) << p.first << std::setw(26) << readerName(lib, p.first) << ": " << p.second << "\n";
    if (c.empty()) os << "  (chua co du lieu)\n";
}

void topBooks(const Library& lib, std::ostream& os, size_t n) {
    os << "TOP " << n << " SACH DUOC MUON NHIEU NHAT\n";
    auto v = sortedDesc(countBorrows(lib, [](const Transaction& t) { return t.isbn; }));
    for (size_t i = 0; i < v.size() && i < n; ++i)
        os << "  " << std::right << std::setw(2) << (i + 1) << ". " << std::left << std::setw(16) << v[i].first
           << std::setw(34) << Utils::cut(bookTitle(lib, v[i].first), 32) << v[i].second << " luot\n";
    if (v.empty()) os << "  (chua co du lieu)\n";
}

void topReaders(const Library& lib, std::ostream& os, size_t n) {
    os << "TOP " << n << " DOC GIA MUON NHIEU NHAT\n";
    auto v = sortedDesc(countBorrows(lib, [](const Transaction& t) { return t.cmnd; }));
    for (size_t i = 0; i < v.size() && i < n; ++i)
        os << "  " << std::right << std::setw(2) << (i + 1) << ". " << std::left << std::setw(15) << v[i].first
           << std::setw(26) << Utils::cut(readerName(lib, v[i].first), 24) << v[i].second << " luot\n";
    if (v.empty()) os << "  (chua co du lieu)\n";
}

void fines(const Library& lib, std::ostream& os) {
    long total = 0;
    int cnt = 0;
    for (const Transaction& t : lib.history())
        if (t.type == Transaction::RETURN && t.amount > 0) { total += t.amount; ++cnt; }
    os << "TIEN PHAT: " << cnt << " luot tra tre, tong " << Utils::money(total) << " VND\n";
}

void printAll(const Library& lib, std::ostream& os) {
    monthly(lib, os);   os << "\n";
    byGenre(lib, os);   os << "\n";
    byReader(lib, os);  os << "\n";
    topBooks(lib, os);  os << "\n";
    topReaders(lib, os); os << "\n";
    fines(lib, os);
}

bool exportReport(const Library& lib, const std::string& path) {
    std::ofstream out(path, std::ios::trunc);
    if (!out) return false;
    out << "BAO CAO THU VIEN - " << Date::today().toString() << "\n"
        << "Sach: " << lib.bookCount() << " | Doc gia: " << lib.readerCount() << " | Phieu muon: " << lib.loanCount() << "\n\n";
    printAll(lib, out);
    return static_cast<bool>(out);
}

}  // namespace Stats
