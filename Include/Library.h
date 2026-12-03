#pragma once
// Library.h - Lớp trung tâm (facade): gom tất cả CTDL và cài đặt nghiệp vụ quản lý thư viện.
//   AVLTree      : sách theo ISBN            BSTTitle   : danh mục sách theo tên
//   HashTable    : độc giả theo CMND         LoanList   : phiếu mượn (danh sách liên kết đơn)
//   DynamicArray : lịch sử giao dịch         Graph      : gợi ý sách cùng thể loại (BFS/DFS)
//   Trie         : autocomplete tên sách (CTDL tự tìm hiểu)
#include <functional>
#include <iosfwd>
#include <string>
#include <vector>
#include "AVLTree.h"
#include "BSTTitle.h"
#include "DynamicArray.h"
#include "FileManager.h"
#include "Graph.h"
#include "HashTable.h"
#include "LoanList.h"
#include "Models.h"
#include "Trie.h"

struct Result {
    bool ok;
    std::string msg;
};

class Library {
public:
    static constexpr long FINE_PER_DAY = 2000;           // tiền phạt mỗi ngày trễ (VND)

    explicit Library(const std::string& dataDir = "data");

    // ---- Lưu trữ ----
    std::string load();                                  // trả về cảnh báo (rỗng nếu OK)
    void save();
    std::string backup();
    void setAutoSave(bool v) { autoSave_ = v; }

    // ---- Sách ----
    Result addBook(const Book& b);
    Result removeBook(const std::string& isbn);
    Result updateBook(const Book& b);                    // sửa theo ISBN (không đổi ISBN)
    const Book* findBook(const std::string& isbn) const { return books_.find(isbn); }
    void forEachBook(const std::function<void(const Book&)>& fn) const { books_.inorder(fn); }
    void printBooksByIsbn(std::ostream& os) const;       // AVL in-order
    void printBooksByTitle(std::ostream& os) const;      // BST in-order
    void printBook(const Book& b, std::ostream& os) const;
    std::vector<std::string> searchPrefix(const std::string& prefix, size_t maxResults) const;  // Trie
    Result importBooks(const std::string& path);
    Result exportBooks(const std::string& path) const;
    Result exportBooksCsv(const std::string& path) const;
    size_t bookCount() const { return books_.size(); }

    // ---- Độc giả ----
    Result addReader(const Reader& r);
    Result removeReader(const std::string& cmnd);
    Result updateReader(const Reader& r);
    const Reader* findReader(const std::string& cmnd) const { return readers_.find(cmnd); }
    void forEachReader(const std::function<void(const Reader&)>& fn) const { readers_.forEach(fn); }
    void printReaders(std::ostream& os) const;
    void printReaderStatsByCard(std::ostream& os) const;
    size_t readerCount() const { return readers_.size(); }

    // ---- Mượn - trả ----
    Result borrow(const std::string& cmnd, const std::string& isbn, const Date& borrowDate, int days,
                  std::string* outLoanId = nullptr);
    Result returnBook(const std::string& loanId, const Date& returnDate, long* outFine = nullptr);
    void printLoans(bool onlyActive, std::ostream& os) const;
    void printHistory(size_t lastN, std::ostream& os) const;
    const DynamicArray<Transaction>& history() const { return history_; }
    size_t loanCount() const { return loans_.size(); }

    // ---- Gợi ý ----
    void suggestSameGenre(const std::string& isbn, size_t maxResults, bool useBfs, std::ostream& os) const;
    void suggestRelated(const std::string& isbn, size_t maxResults, std::ostream& os) const;  // theo lịch sử mượn

    // ---- Dữ liệu mẫu (>= 50 sách, >= 20 độc giả, >= 30 phiếu mượn) ----
    Result seedSampleData();

private:
    FileManager files_;
    AVLTree books_;
    BSTTitle titleIndex_;
    Trie trie_;
    HashTable readers_;
    LoanList loans_;
    DynamicArray<Transaction> history_;
    Graph graph_;
    int nextLoanNo_ = 1;
    bool autoSave_ = true;

    static std::string validateBook(const Book& b);
    static std::string validateReader(const Reader& r);
    Result addBookCore(const Book& b);
    void rebuildGraph();
    void afterChange() { if (autoSave_) save(); }
    void log(const std::string& msg) const { files_.appendLog(msg); }
};
