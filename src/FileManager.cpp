#include "FileManager.h"
#include <cstdint>
#include <filesystem>
#include <fstream>
#include <sstream>
#include <stdexcept>
#include "Date.h"

namespace fs = std::filesystem;

namespace {
const uint32_t MAGIC = 0x4C494231;  // "LIB1" - nhận diện file của chương trình
enum Tag : uint32_t { TAG_BOOKS = 1, TAG_READERS = 2, TAG_LOANS = 3, TAG_HISTORY = 4 };

// ---- Hàm ghi/đọc nguyên thủy ----
void wU32(std::ostream& o, uint32_t v) { o.write(reinterpret_cast<const char*>(&v), sizeof v); }
void wI64(std::ostream& o, int64_t v) { o.write(reinterpret_cast<const char*>(&v), sizeof v); }
void wStr(std::ostream& o, const std::string& s) {
    wU32(o, static_cast<uint32_t>(s.size()));
    o.write(s.data(), static_cast<std::streamsize>(s.size()));
}
void wDate(std::ostream& o, const Date& d) {
    wU32(o, static_cast<uint32_t>(d.day));
    wU32(o, static_cast<uint32_t>(d.month));
    wU32(o, static_cast<uint32_t>(d.year));
}

bool rU32(std::istream& i, uint32_t& v) { return static_cast<bool>(i.read(reinterpret_cast<char*>(&v), sizeof v)); }
bool rI64(std::istream& i, int64_t& v) { return static_cast<bool>(i.read(reinterpret_cast<char*>(&v), sizeof v)); }
bool rInt(std::istream& i, int& v) {
    uint32_t u;
    if (!rU32(i, u)) return false;
    v = static_cast<int>(u);
    return true;
}
bool rStr(std::istream& i, std::string& s) {
    uint32_t n;
    if (!rU32(i, n) || n > 1000000) return false;        // chặn độ dài vô lý do file hỏng
    s.resize(n);
    return n == 0 || static_cast<bool>(i.read(&s[0], n));
}
bool rDate(std::istream& i, Date& d) { return rInt(i, d.day) && rInt(i, d.month) && rInt(i, d.year); }

void writeHeader(std::ostream& o, Tag tag, size_t count) {
    wU32(o, MAGIC);
    wU32(o, tag);
    wU32(o, static_cast<uint32_t>(count));
}

// Mở file để đọc; trả về false nếu file chưa tồn tại. Ném lỗi nếu header sai.
bool openForRead(const std::string& path, Tag tag, std::ifstream& in, uint32_t& count) {
    if (!fs::exists(path)) return false;
    in.open(path, std::ios::binary);
    if (!in) throw std::runtime_error("Khong mo duoc file: " + path);
    uint32_t magic = 0, t = 0;
    if (!rU32(in, magic) || !rU32(in, t) || !rU32(in, count) || magic != MAGIC || t != tag)
        throw std::runtime_error("File bi hong hoac sai dinh dang: " + path);
    return true;
}

std::ofstream openForWrite(const std::string& path) {
    std::ofstream out(path, std::ios::binary | std::ios::trunc);
    if (!out) throw std::runtime_error("Khong ghi duoc file: " + path);
    return out;
}

void checkRead(bool ok, const std::string& path) {
    if (!ok) throw std::runtime_error("Du lieu trong file bi thieu/hong: " + path);
}

std::vector<std::string> split(const std::string& s, char sep) {
    std::vector<std::string> parts;
    std::string cur;
    std::istringstream iss(s);
    while (std::getline(iss, cur, sep)) parts.push_back(cur);
    if (!s.empty() && s.back() == sep) parts.push_back("");
    return parts;
}

std::string trimStr(const std::string& s) {
    size_t b = s.find_first_not_of(" \t\r\n"), e = s.find_last_not_of(" \t\r\n");
    return b == std::string::npos ? "" : s.substr(b, e - b + 1);
}

std::string csvField(const std::string& s) {
    std::string out = "\"";
    for (char c : s) out += (c == '"') ? "\"\"" : std::string(1, c);
    return out + "\"";
}
}  // namespace

FileManager::FileManager(const std::string& dataDir) : dir_(dataDir) {
    std::error_code ec;
    fs::create_directories(dir_, ec);                    // tạo thư mục data nếu chưa có
}

std::string FileManager::path(const std::string& file) const { return (fs::path(dir_) / file).string(); }

// ================= BOOKS =================
void FileManager::saveBooks(const std::vector<Book>& v) const {
    std::ofstream out = openForWrite(path("books.dat"));
    writeHeader(out, TAG_BOOKS, v.size());
    for (const Book& b : v) {
        wStr(out, b.isbn); wStr(out, b.title); wStr(out, b.author); wStr(out, b.genre);
        wU32(out, static_cast<uint32_t>(b.year));
        wU32(out, static_cast<uint32_t>(b.quantity));
        wU32(out, static_cast<uint32_t>(b.available));
    }
}

std::vector<Book> FileManager::loadBooks() const {
    std::vector<Book> v;
    std::ifstream in;
    uint32_t n;
    std::string p = path("books.dat");
    if (!openForRead(p, TAG_BOOKS, in, n)) return v;
    for (uint32_t k = 0; k < n; ++k) {
        Book b;
        checkRead(rStr(in, b.isbn) && rStr(in, b.title) && rStr(in, b.author) && rStr(in, b.genre) &&
                      rInt(in, b.year) && rInt(in, b.quantity) && rInt(in, b.available), p);
        v.push_back(b);
    }
    return v;
}

// ================= READERS =================
void FileManager::saveReaders(const std::vector<Reader>& v) const {
    std::ofstream out = openForWrite(path("readers.dat"));
    writeHeader(out, TAG_READERS, v.size());
    for (const Reader& r : v) {
        wStr(out, r.cmnd); wStr(out, r.name); wStr(out, r.email); wStr(out, r.phone);
        wU32(out, static_cast<uint32_t>(r.cardType));
    }
}

std::vector<Reader> FileManager::loadReaders() const {
    std::vector<Reader> v;
    std::ifstream in;
    uint32_t n;
    std::string p = path("readers.dat");
    if (!openForRead(p, TAG_READERS, in, n)) return v;
    for (uint32_t k = 0; k < n; ++k) {
        Reader r;
        checkRead(rStr(in, r.cmnd) && rStr(in, r.name) && rStr(in, r.email) && rStr(in, r.phone) &&
                      rInt(in, r.cardType), p);
        v.push_back(r);
    }
    return v;
}

// ================= LOANS =================
void FileManager::saveLoans(const std::vector<Loan>& v) const {
    std::ofstream out = openForWrite(path("loans.dat"));
    writeHeader(out, TAG_LOANS, v.size());
    for (const Loan& l : v) {
        wStr(out, l.id); wStr(out, l.cmnd); wStr(out, l.isbn);
        wDate(out, l.borrowDate); wDate(out, l.dueDate); wDate(out, l.returnDate);
        wU32(out, l.returned ? 1u : 0u);
        wI64(out, l.fine);
    }
}

std::vector<Loan> FileManager::loadLoans() const {
    std::vector<Loan> v;
    std::ifstream in;
    uint32_t n;
    std::string p = path("loans.dat");
    if (!openForRead(p, TAG_LOANS, in, n)) return v;
    for (uint32_t k = 0; k < n; ++k) {
        Loan l;
        uint32_t ret = 0;
        int64_t fine = 0;
        checkRead(rStr(in, l.id) && rStr(in, l.cmnd) && rStr(in, l.isbn) && rDate(in, l.borrowDate) &&
                      rDate(in, l.dueDate) && rDate(in, l.returnDate) && rU32(in, ret) && rI64(in, fine), p);
        l.returned = ret != 0;
        l.fine = static_cast<long>(fine);
        v.push_back(l);
    }
    return v;
}

// ================= HISTORY =================
void FileManager::saveHistory(const std::vector<Transaction>& v) const {
    std::ofstream out = openForWrite(path("history.dat"));
    writeHeader(out, TAG_HISTORY, v.size());
    for (const Transaction& t : v) {
        wU32(out, static_cast<uint32_t>(t.type));
        wStr(out, t.loanId); wStr(out, t.cmnd); wStr(out, t.isbn);
        wDate(out, t.date);
        wI64(out, t.amount);
    }
}

std::vector<Transaction> FileManager::loadHistory() const {
    std::vector<Transaction> v;
    std::ifstream in;
    uint32_t n;
    std::string p = path("history.dat");
    if (!openForRead(p, TAG_HISTORY, in, n)) return v;
    for (uint32_t k = 0; k < n; ++k) {
        Transaction t;
        int64_t amount = 0;
        checkRead(rInt(in, t.type) && rStr(in, t.loanId) && rStr(in, t.cmnd) && rStr(in, t.isbn) &&
                      rDate(in, t.date) && rI64(in, amount), p);
        t.amount = static_cast<long>(amount);
        v.push_back(t);
    }
    return v;
}

// ================= TEXT =================
void FileManager::appendLog(const std::string& message) const {
    std::ofstream out(path("log.txt"), std::ios::app);
    if (out) out << "[" << Date::nowString() << "] " << message << "\n";
}

void FileManager::exportBooksText(const std::string& p, const std::vector<Book>& v) {
    std::ofstream out(p, std::ios::trunc);
    if (!out) throw std::runtime_error("Khong ghi duoc file: " + p);
    for (const Book& b : v)
        out << b.isbn << '|' << b.title << '|' << b.author << '|' << b.genre << '|' << b.year << '|'
            << b.quantity << '\n';
}

std::vector<Book> FileManager::importBooksText(const std::string& p, int& badLines) {
    std::ifstream in(p);
    if (!in) throw std::runtime_error("Khong mo duoc file: " + p);
    std::vector<Book> v;
    badLines = 0;
    std::string line;
    while (std::getline(in, line)) {
        if (trimStr(line).empty()) continue;
        auto f = split(line, '|');
        if (f.size() != 6) { ++badLines; continue; }
        try {
            Book b;
            b.isbn = trimStr(f[0]); b.title = trimStr(f[1]); b.author = trimStr(f[2]); b.genre = trimStr(f[3]);
            b.year = std::stoi(f[4]);
            b.quantity = std::stoi(f[5]);
            v.push_back(b);
        } catch (...) {
            ++badLines;
        }
    }
    return v;
}

void FileManager::exportBooksCsv(const std::string& p, const std::vector<Book>& v) {
    std::ofstream out(p, std::ios::trunc);
    if (!out) throw std::runtime_error("Khong ghi duoc file: " + p);
    out << "ISBN,Ten sach,Tac gia,The loai,Nam XB,So luong,Con lai\n";
    for (const Book& b : v)
        out << csvField(b.isbn) << ',' << csvField(b.title) << ',' << csvField(b.author) << ','
            << csvField(b.genre) << ',' << b.year << ',' << b.quantity << ',' << b.available << '\n';
}

// ================= BACKUP =================
std::string FileManager::backup() const {
    Date t = Date::today();
    char name[16];
    std::snprintf(name, sizeof name, "%04d%02d%02d", t.year, t.month, t.day);
    fs::path target = fs::path(dir_) / "backup" / name;
    fs::create_directories(target);
    for (const char* f : {"books.dat", "readers.dat", "loans.dat", "history.dat", "log.txt"}) {
        fs::path src = fs::path(dir_) / f;
        if (fs::exists(src)) fs::copy_file(src, target / f, fs::copy_options::overwrite_existing);
    }
    return target.string();
}
