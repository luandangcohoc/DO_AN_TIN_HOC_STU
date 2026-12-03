#pragma once
// LoanList.h - Danh sách liên kết đơn lưu các phiếu mượn (thêm cuối O(1), tìm O(n)).
#include <cstddef>
#include <functional>
#include <string>
#include "Models.h"

class LoanList {
public:
    LoanList() = default;
    ~LoanList() { clear(); }
    LoanList(const LoanList&) = delete;
    LoanList& operator=(const LoanList&) = delete;

    void push_back(const Loan& l);
    Loan* find(const std::string& id);
    bool remove(const std::string& id);
    void forEach(const std::function<void(const Loan&)>& visit) const;
    void clear();
    size_t size() const { return size_; }

private:
    struct Node {
        Loan data;
        Node* next = nullptr;
        explicit Node(const Loan& l) : data(l) {}
    };
    Node* head_ = nullptr;
    Node* tail_ = nullptr;     // giữ con trỏ đuôi để thêm cuối O(1)
    size_t size_ = 0;
};
