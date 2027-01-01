#pragma once

#include <cstddef>
#include <functional>
#include <string>
#include "Models.h"

class HashTable {
public:
    explicit HashTable(size_t capacity = 31);
    ~HashTable();
    HashTable(const HashTable&) = delete;
    HashTable& operator=(const HashTable&) = delete;

    bool insert(const Reader& r);                        
    bool remove(const std::string& cmnd);
    Reader* find(const std::string& cmnd);
    const Reader* find(const std::string& cmnd) const;
    void forEach(const std::function<void(const Reader&)>& visit) const;
    void clear();

    size_t size() const { return count_; }
    size_t bucketCount() const { return cap_; }
    size_t maxChainLength() const;

private:
    struct Node {
        Reader data;
        Node* next;
        Node(const Reader& r, Node* n) : data(r), next(n) {}
    };
    Node** buckets_;
    size_t cap_;
    size_t count_ = 0;

    size_t hashOf(const std::string& key) const;         // djb2
    void rehash(size_t newCap);
};
