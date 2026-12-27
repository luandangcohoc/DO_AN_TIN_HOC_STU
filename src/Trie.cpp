#include "Trie.h"
#include <algorithm>
#include "Utils.h"

Trie::Node::Node() {
    for (auto& c : child) c = nullptr;
}

Trie::Trie() : root_(new Node()) {}
Trie::~Trie() { destroy(root_); }

void Trie::destroy(Node* n) {
    if (!n) return;
    for (auto c : n->child) destroy(c);
    delete n;
}

void Trie::clear() {
    destroy(root_);
    root_ = new Node();
    nodes_ = 1;
}

void Trie::insert(const std::string& title, const std::string& isbn) {
    Node* cur = root_;
    for (unsigned char ch : Utils::toLower(title)) {
        if (!cur->child[ch]) {
            cur->child[ch] = new Node();
            ++nodes_;
        }
        cur = cur->child[ch];
    }
    if (std::find(cur->isbns.begin(), cur->isbns.end(), isbn) == cur->isbns.end())
        cur->isbns.push_back(isbn);
}

bool Trie::remove(const std::string& title, const std::string& isbn) {
    Node* cur = root_;
    for (unsigned char ch : Utils::toLower(title)) {
        cur = cur->child[ch];
        if (!cur) return false;
    }
    auto it = std::find(cur->isbns.begin(), cur->isbns.end(), isbn);
    if (it == cur->isbns.end()) return false;
    cur->isbns.erase(it);                                // (không cắt tỉa nhánh rỗng cho đơn giản)
    return true;
}

// Duyệt DFS các nút con theo thứ tự byte tăng dần -> kết quả tự nhiên theo thứ tự từ điển.
void Trie::collect(const Node* n, std::vector<std::string>& out, size_t maxResults) const {
    if (out.size() >= maxResults) return;
    for (const auto& isbn : n->isbns) {
        if (out.size() >= maxResults) return;
        out.push_back(isbn);
    }
    for (int c = 0; c < 256; ++c)
        if (n->child[c]) collect(n->child[c], out, maxResults);
}

std::vector<std::string> Trie::autocomplete(const std::string& prefix, size_t maxResults) const {
    std::vector<std::string> out;
    const Node* cur = root_;
    for (unsigned char ch : Utils::toLower(prefix)) {    // đi theo tiền tố
        cur = cur->child[ch];
        if (!cur) return out;
    }
    collect(cur, out, maxResults);                       // thu thập mọi sách trong cây con
    return out;
}
