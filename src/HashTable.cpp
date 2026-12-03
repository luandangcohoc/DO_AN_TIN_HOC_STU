#include "HashTable.h"
#include <algorithm>

HashTable::HashTable(size_t capacity) : cap_(capacity < 7 ? 7 : capacity) {
    buckets_ = new Node*[cap_]();                        // () -> khởi tạo toàn bộ về nullptr
}

HashTable::~HashTable() {
    clear();
    delete[] buckets_;
}

size_t HashTable::hashOf(const std::string& key) const {
    size_t h = 5381;                                     // djb2: h = h*33 + c
    for (unsigned char c : key) h = ((h << 5) + h) + c;
    return h % cap_;
}

void HashTable::rehash(size_t newCap) {
    Node** nb = new Node*[newCap]();
    size_t oldCap = cap_;
    Node** old = buckets_;
    cap_ = newCap;                                       // hashOf dùng cap_ mới
    for (size_t i = 0; i < oldCap; ++i) {
        Node* n = old[i];
        while (n) {                                      // chuyển nguyên nút sang bucket mới
            Node* next = n->next;
            size_t idx = hashOf(n->data.cmnd);
            n->next = nb[idx];
            nb[idx] = n;
            n = next;
        }
    }
    delete[] old;
    buckets_ = nb;
}

bool HashTable::insert(const Reader& r) {
    if (find(r.cmnd)) return false;
    if (static_cast<double>(count_ + 1) / cap_ > 0.75) rehash(cap_ * 2 + 1);
    size_t idx = hashOf(r.cmnd);
    buckets_[idx] = new Node(r, buckets_[idx]);          // chèn đầu chuỗi: O(1)
    ++count_;
    return true;
}

bool HashTable::remove(const std::string& cmnd) {
    size_t idx = hashOf(cmnd);
    Node* prev = nullptr;
    for (Node* n = buckets_[idx]; n; prev = n, n = n->next) {
        if (n->data.cmnd == cmnd) {
            (prev ? prev->next : buckets_[idx]) = n->next;
            delete n;
            --count_;
            return true;
        }
    }
    return false;
}

const Reader* HashTable::find(const std::string& cmnd) const {
    for (Node* n = buckets_[hashOf(cmnd)]; n; n = n->next)
        if (n->data.cmnd == cmnd) return &n->data;
    return nullptr;
}

Reader* HashTable::find(const std::string& cmnd) {
    return const_cast<Reader*>(static_cast<const HashTable*>(this)->find(cmnd));
}

void HashTable::forEach(const std::function<void(const Reader&)>& visit) const {
    for (size_t i = 0; i < cap_; ++i)
        for (Node* n = buckets_[i]; n; n = n->next) visit(n->data);
}

void HashTable::clear() {
    for (size_t i = 0; i < cap_; ++i) {
        Node* n = buckets_[i];
        while (n) {
            Node* next = n->next;
            delete n;
            n = next;
        }
        buckets_[i] = nullptr;
    }
    count_ = 0;
}

size_t HashTable::maxChainLength() const {
    size_t best = 0;
    for (size_t i = 0; i < cap_; ++i) {
        size_t len = 0;
        for (Node* n = buckets_[i]; n; n = n->next) ++len;
        best = std::max(best, len);
    }
    return best;
}
