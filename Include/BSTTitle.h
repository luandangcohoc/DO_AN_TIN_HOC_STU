#pragma once
// BSTTitle.h - Cây nhị phân tìm kiếm (BST, KHÔNG cân bằng) dùng để in danh mục sách theo TÊN.
// Khóa so sánh: (tên sách viết thường, ISBN) -> duyệt in-order cho danh sách sắp theo tên.
#include <cstddef>
#include <functional>
#include <string>

class BSTTitle {
public:
    struct Node {
        std::string key;   // tên sách (đã chuyển chữ thường)
        std::string isbn;
        Node* left = nullptr;
        Node* right = nullptr;
        Node(std::string k, std::string i) : key(std::move(k)), isbn(std::move(i)) {}
    };

    BSTTitle() = default;
    ~BSTTitle() { clear(); }
    BSTTitle(const BSTTitle&) = delete;
    BSTTitle& operator=(const BSTTitle&) = delete;

    bool insert(const std::string& title, const std::string& isbn);
    bool remove(const std::string& title, const std::string& isbn);
    bool containsTitle(const std::string& title) const;
    void inorder(const std::function<void(const std::string& isbn)>& visit) const;
    void clear();
    size_t size() const { return size_; }
    int height() const;

private:
    Node* root_ = nullptr;
    size_t size_ = 0;
};
