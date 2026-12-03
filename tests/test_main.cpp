// test_main.cpp - Unit test + integration test tự viết (không cần thư viện test ngoài).
// Build: xem Makefile (make test) hoặc CMake target RunTests.
#include <cmath>
#include <filesystem>
#include <iostream>
#include <string>
#include "AVLTree.h"
#include "BSTTitle.h"
#include "Date.h"
#include "DynamicArray.h"
#include "Graph.h"
#include "HashTable.h"
#include "Library.h"
#include "LoanList.h"
#include "Trie.h"

static int g_fail = 0, g_total = 0;
#define CHECK(cond)                                                              \
    do {                                                                         \
        ++g_total;                                                               \
        if (!(cond)) { ++g_fail; std::cout << "  FAIL: " #cond " (dong " << __LINE__ << ")\n"; } \
    } while (0)

static Book mkBook(const std::string& isbn, const std::string& title, const std::string& genre = "G", int qty = 2) {
    Book b;
    b.isbn = isbn; b.title = title; b.author = "A"; b.genre = genre; b.year = 2020; b.quantity = qty; b.available = qty;
    return b;
}
static Reader mkReader(const std::string& cmnd, int type = 1) {
    Reader r;
    r.cmnd = cmnd; r.name = "Ten " + cmnd; r.email = "a@b.com"; r.phone = "0901234567"; r.cardType = type;
    return r;
}

static void testDate() {
    std::cout << "[Date]\n";
    Date a(28, 2, 2024), b;
    CHECK(Date::parse("29/02/2024", b));
    CHECK(daysBetween(a, b) == 1);                 // 2024 là năm nhuận
    CHECK(!Date::parse("31/04/2025", b));
    CHECK(Date(31, 12, 2025).addDays(1).toString() == "01/01/2026");
}

static void testAVL() {
    std::cout << "[AVL]\n";
    AVLTree t;
    for (int i = 0; i < 1000; ++i) CHECK(t.insert(mkBook(std::to_string(100000 + i), "t")));
    CHECK(!t.insert(mkBook("100005", "dup")));
    CHECK(t.size() == 1000);
    CHECK(t.height() <= 14);                        // 1.44*log2(1000) ~ 14.4 -> luôn cân bằng dù chèn tăng dần
    CHECK(t.find("100500") != nullptr);
    CHECK(t.remove("100500") && t.find("100500") == nullptr);
    CHECK(!t.remove("999999"));
    std::string prev;
    bool sorted = true;
    t.inorder([&](const Book& b) { if (!prev.empty() && prev >= b.isbn) sorted = false; prev = b.isbn; });
    CHECK(sorted);
    for (int i = 0; i < 1000; i += 2) t.remove(std::to_string(100000 + i));
    CHECK(t.height() <= 12);
}

static void testBST() {
    std::cout << "[BST]\n";
    BSTTitle t;
    CHECK(t.insert("Banana", "2"));
    CHECK(t.insert("apple", "1"));
    CHECK(t.insert("Cherry", "3"));
    CHECK(!t.insert("APPLE", "1"));
    std::string order;
    t.inorder([&](const std::string& isbn) { order += isbn; });
    CHECK(order == "123");
    CHECK(t.containsTitle("BANANA"));
    CHECK(t.remove("banana", "2") && !t.containsTitle("banana"));
}

static void testHash() {
    std::cout << "[Hash]\n";
    HashTable h(7);
    for (int i = 0; i < 500; ++i) CHECK(h.insert(mkReader(std::to_string(100000000 + i))));
    CHECK(!h.insert(mkReader("100000010")));
    CHECK(h.size() == 500 && h.bucketCount() > 7);   // đã rehash
    CHECK(h.find("100000499") != nullptr);
    CHECK(h.remove("100000499") && h.find("100000499") == nullptr);
    size_t n = 0;
    h.forEach([&](const Reader&) { ++n; });
    CHECK(n == 499);
}

static void testListAndArray() {
    std::cout << "[LinkedList + DynamicArray]\n";
    LoanList l;
    for (int i = 0; i < 5; ++i) { Loan x; x.id = "L" + std::to_string(i); l.push_back(x); }
    CHECK(l.size() == 5 && l.find("L3"));
    CHECK(l.remove("L4"));                           // xóa đuôi
    Loan y; y.id = "NEW";
    l.push_back(y);                                  // thêm cuối phải còn đúng sau khi xóa đuôi
    CHECK(l.find("NEW") && l.size() == 5);
    DynamicArray<int> a;
    for (int i = 0; i < 100; ++i) a.push_back(i);
    CHECK(a.size() == 100 && a[99] == 99 && a.capacity() >= 100);
}

static void testTrieGraph() {
    std::cout << "[Trie + Graph]\n";
    Trie t;
    t.insert("Lap trinh C++", "1");
    t.insert("Lap trinh Java", "2");
    t.insert("Lich su", "3");
    CHECK(t.autocomplete("lap", 10).size() == 2);
    CHECK(t.autocomplete("L", 10).size() == 3);
    CHECK(t.autocomplete("L", 2).size() == 2);
    CHECK(t.autocomplete("xyz", 10).empty());
    CHECK(t.remove("Lich su", "3") && t.autocomplete("lich", 10).empty());

    Graph g;
    g.addBook("a", "X"); g.addBook("b", "Y"); g.addBook("c", "X"); g.addBook("d", "X");
    CHECK(g.bfs("a", 10).size() == 2 && g.dfs("a", 10).size() == 2);   // b khác thể loại
    CHECK(g.bfs("b", 10).empty());
}

static void testLibrary() {
    std::cout << "[Library: muon/tra/phat/luu file]\n";
    const std::string dir = "test_data_tmp";
    std::filesystem::remove_all(dir);
    {
        Library lib(dir);
        lib.setAutoSave(false);
        CHECK(lib.addBook(mkBook("B1", "Sach 1", "G", 1)).ok);
        CHECK(lib.addBook(mkBook("B2", "Sach 2")).ok);
        CHECK(lib.addBook(mkBook("B3", "Sach 3")).ok);
        CHECK(lib.addBook(mkBook("B4", "Sach 4")).ok);
        CHECK(!lib.addBook(mkBook("B1", "Trung")).ok);
        CHECK(lib.addReader(mkReader("123456789", 3)).ok);       // thẻ Khách: tối đa 2 cuốn
        CHECK(lib.addReader(mkReader("987654321", 1)).ok);
        CHECK(!lib.addReader(mkReader("12345", 1)).ok);          // CMND sai

        Date d0(1, 1, 2026);
        std::string id1, id2;
        CHECK(lib.borrow("123456789", "B1", d0, 14, &id1).ok);
        CHECK(!lib.borrow("987654321", "B1", d0, 14).ok);        // hết sách
        CHECK(lib.borrow("123456789", "B2", d0, 14, &id2).ok);
        CHECK(!lib.borrow("123456789", "B3", d0, 14).ok);        // vượt giới hạn 2 cuốn
        CHECK(!lib.removeBook("B1").ok);                         // đang được mượn
        CHECK(!lib.borrow("123456789", "B3", d0.addDays(20), 14).ok);   // đang có phiếu quá hạn

        long fine = 0;
        CHECK(lib.returnBook(id1, d0.addDays(20), &fine).ok);    // hạn 15/01, trả 21/01 -> trễ 6 ngày
        CHECK(fine == 6 * Library::FINE_PER_DAY);
        CHECK(!lib.returnBook(id1, d0.addDays(21)).ok);          // trả lần 2
        CHECK(lib.returnBook(id2, d0.addDays(10), &fine).ok && fine == 0);
        CHECK(lib.findBook("B1")->available == 1);
        CHECK(lib.borrow("123456789", "B3", d0.addDays(30), 14).ok);

        CHECK(lib.searchPrefix("sach", 10).size() == 4);
        lib.save();
    }
    {
        Library lib2(dir);                                       // nạp lại từ file nhị phân
        CHECK(lib2.load().empty());
        CHECK(lib2.bookCount() == 4 && lib2.readerCount() == 2 && lib2.loanCount() == 3);
        CHECK(lib2.history().size() == 5);
        std::string id;
        CHECK(lib2.borrow("987654321", "B1", Date(1, 3, 2026), 7, &id).ok);
        CHECK(id == "PM0004");                                   // bộ đếm mã phiếu được khôi phục
    }
    {
        Library lib3("test_data_tmp_seed");
        lib3.setAutoSave(false);
        CHECK(lib3.seedSampleData().ok);
        CHECK(lib3.bookCount() >= 50 && lib3.readerCount() >= 20 && lib3.loanCount() >= 30);
        std::filesystem::remove_all("test_data_tmp_seed");
    }
    std::filesystem::remove_all(dir);
}

int main() {
    testDate();
    testAVL();
    testBST();
    testHash();
    testListAndArray();
    testTrieGraph();
    testLibrary();
    std::cout << "\nKet qua: " << (g_total - g_fail) << "/" << g_total << " kiem tra dung\n";
    return g_fail == 0 ? 0 : 1;
}
