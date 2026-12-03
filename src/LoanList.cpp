#include "LoanList.h"

void LoanList::push_back(const Loan& l) {
    Node* n = new Node(l);
    if (tail_) tail_->next = n;
    else head_ = n;
    tail_ = n;
    ++size_;
}

Loan* LoanList::find(const std::string& id) {
    for (Node* n = head_; n; n = n->next)
        if (n->data.id == id) return &n->data;
    return nullptr;
}

bool LoanList::remove(const std::string& id) {
    Node* prev = nullptr;
    for (Node* n = head_; n; prev = n, n = n->next) {
        if (n->data.id == id) {
            (prev ? prev->next : head_) = n->next;
            if (n == tail_) tail_ = prev;                // xóa nút cuối thì cập nhật đuôi
            delete n;
            --size_;
            return true;
        }
    }
    return false;
}

void LoanList::forEach(const std::function<void(const Loan&)>& visit) const {
    for (Node* n = head_; n; n = n->next) visit(n->data);
}

void LoanList::clear() {
    Node* n = head_;
    while (n) {
        Node* next = n->next;
        delete n;
        n = next;
    }
    head_ = tail_ = nullptr;
    size_ = 0;
}
