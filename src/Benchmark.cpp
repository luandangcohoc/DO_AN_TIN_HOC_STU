#include "Benchmark.h"
#include <chrono>
#include <iomanip>
#include <ostream>
#include <string>
#include <vector>
#include "AVLTree.h"
#include "BSTTitle.h"
#include "HashTable.h"
#include "Trie.h"

namespace {
using Clock = std::chrono::steady_clock;

double msSince(Clock::time_point t0) {
    return std::chrono::duration<double, std::milli>(Clock::now() - t0).count();
}

std::string key(int i) {                       // "k000123": thứ tự từ điển tăng dần theo i
    std::string s = std::to_string(i);
    return "k" + std::string(6 - s.size(), '0') + s;
}

void row(std::ostream& os, const std::string& name, double a, double b) {
    os << "  " << std::left << std::setw(26) << name << std::right << std::setw(12) << std::fixed
       << std::setprecision(3) << a << std::setw(14) << b << "\n";
}
}  // namespace

void Benchmark::run(std::ostream& os, int n) {
    volatile size_t sink = 0;                  // chống trình biên dịch tối ưu bỏ đoạn đo
    os << "BENCHMARK voi n = " << n << " (don vi: ms)\n";

    // 1) AVL vs BST: chèn n khóa TĂNG DẦN (trường hợp xấu nhất của BST -> thoái hóa thành danh sách)
    {
        AVLTree avl;
        BSTTitle bst;
        auto t0 = Clock::now();
        for (int i = 0; i < n; ++i) { Book b; b.isbn = key(i); avl.insert(b); }
        double avlIns = msSince(t0);
        t0 = Clock::now();
        for (int i = 0; i < n; ++i) bst.insert(key(i), key(i));
        double bstIns = msSince(t0);
        t0 = Clock::now();
        for (int i = 0; i < n; ++i) sink += avl.find(key(i)) ? 1 : 0;
        double avlFind = msSince(t0);
        t0 = Clock::now();
        for (int i = 0; i < n; ++i) sink += bst.containsTitle(key(i)) ? 1 : 0;
        double bstFind = msSince(t0);
        os << "\n1) AVL vs BST (khoa chen tang dan)\n";
        os << "  " << std::left << std::setw(26) << "Thao tac" << std::right << std::setw(12) << "AVL" << std::setw(14) << "BST" << "\n";
        row(os, "Chen n phan tu", avlIns, bstIns);
        row(os, "Tim n phan tu", avlFind, bstFind);
        os << "  Chieu cao cay: AVL = " << avl.height() << ", BST = " << bst.height() << "\n";
    }

    // 2) Hash Table vs tìm tuần tự theo CMND
    {
        HashTable ht;
        std::vector<Reader> arr;
        for (int i = 0; i < n; ++i) { Reader r; r.cmnd = key(i); ht.insert(r); arr.push_back(r); }
        auto t0 = Clock::now();
        for (int i = 0; i < n; ++i) sink += ht.find(key(i)) ? 1 : 0;
        double hashFind = msSince(t0);
        t0 = Clock::now();
        for (int i = 0; i < n; ++i) {
            std::string k = key(i);
            for (const Reader& r : arr) if (r.cmnd == k) { sink += 1; break; }
        }
        double seqFind = msSince(t0);
        os << "\n2) Hash Table vs tim tuan tu (tim n CMND)\n";
        os << "  " << std::left << std::setw(26) << "Thao tac" << std::right << std::setw(12) << "Hash" << std::setw(14) << "Tuan tu" << "\n";
        row(os, "Tim n phan tu", hashFind, seqFind);
        os << "  Hash: " << ht.bucketCount() << " bucket, chuoi dai nhat = " << ht.maxChainLength() << "\n";
    }

    // 3) Trie vs duyệt tuyến tính tìm theo tiền tố
    {
        Trie trie;
        std::vector<std::string> titles;
        for (int i = 0; i < n; ++i) { titles.push_back(key(i)); trie.insert(titles.back(), titles.back()); }
        const int queries = 200;
        auto t0 = Clock::now();
        for (int q = 0; q < queries; ++q) sink += trie.autocomplete("k00" + std::to_string(q % 10), 10).size();
        double trieT = msSince(t0);
        t0 = Clock::now();
        for (int q = 0; q < queries; ++q) {
            std::string p = "k00" + std::to_string(q % 10);
            size_t found = 0;
            for (const std::string& t : titles)
                if (t.compare(0, p.size(), p) == 0 && ++found >= 10) break;
            sink += found;
        }
        double linT = msSince(t0);
        os << "\n3) Trie vs duyet tuyen tinh (" << queries << " truy van tien to, lay 10 ket qua)\n";
        os << "  " << std::left << std::setw(26) << "Thao tac" << std::right << std::setw(12) << "Trie" << std::setw(14) << "Tuyen tinh" << "\n";
        row(os, "Autocomplete", trieT, linT);
        os << "  So nut Trie: " << trie.nodeCount() << "\n";
    }
    (void)sink;
}
