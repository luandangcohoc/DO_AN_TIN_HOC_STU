#pragma once
// Trie.h - CTDL TỰ TÌM HIỂU: cây tiền tố (Trie) cài đặt từ đầu, dùng autocomplete tên sách.
// Thêm/tìm theo tiền tố: O(L) với L = độ dài chuỗi, không phụ thuộc số lượng sách.
#include <string>
#include <vector>

class Trie {
public:
    Trie();
    ~Trie();
    Trie(const Trie&) = delete;
    Trie& operator=(const Trie&) = delete;

    void insert(const std::string& title, const std::string& isbn);
    bool remove(const std::string& title, const std::string& isbn);
    // Trả về tối đa maxResults ISBN của các sách có tên bắt đầu bằng prefix (không phân biệt hoa/thường).
    std::vector<std::string> autocomplete(const std::string& prefix, size_t maxResults) const;
    void clear();
    size_t nodeCount() const { return nodes_; }

private:
    struct Node {
        Node* child[256];                                // mỗi byte ứng với 1 nhánh
        std::vector<std::string> isbns;                  // các sách có tên kết thúc tại nút này
        Node();
    };
    Node* root_;
    size_t nodes_ = 1;

    static void destroy(Node* n);
    void collect(const Node* n, std::vector<std::string>& out, size_t maxResults) const;
};
