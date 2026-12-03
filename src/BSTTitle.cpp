#include "BSTTitle.h"
#include <algorithm>
#include "Utils.h"

namespace {
using Node = BSTTitle::Node;

int cmp(const std::string& k, const std::string& isbn, const Node& n) {
    int c = k.compare(n.key);
    return c != 0 ? c : isbn.compare(n.isbn);
}

Node* removeRec(Node* n, const std::string& k, const std::string& isbn, bool& removed) {
    if (!n) return nullptr;
    int c = cmp(k, isbn, *n);
    if (c < 0) n->left = removeRec(n->left, k, isbn, removed);
    else if (c > 0) n->right = removeRec(n->right, k, isbn, removed);
    else {
        removed = true;
        if (!n->left || !n->right) {
            Node* child = n->left ? n->left : n->right;
            delete n;
            return child;
        }
        Node* m = n->right;                       // nút kế tiếp (nhỏ nhất bên phải)
        while (m->left) m = m->left;
        n->key = m->key;
        n->isbn = m->isbn;
        bool dummy = false;
        n->right = removeRec(n->right, m->key, m->isbn, dummy);
    }
    return n;
}

void inorderRec(const Node* n, const std::function<void(const std::string&)>& visit) {
    if (!n) return;
    inorderRec(n->left, visit);
    visit(n->isbn);
    inorderRec(n->right, visit);
}

void destroy(Node* n) {
    if (!n) return;
    destroy(n->left);
    destroy(n->right);
    delete n;
}

int heightRec(const Node* n) { return n ? 1 + std::max(heightRec(n->left), heightRec(n->right)) : 0; }
}  // namespace

bool BSTTitle::insert(const std::string& title, const std::string& isbn) {
    std::string k = Utils::toLower(title);
    Node** cur = &root_;                           // con trỏ tới con trỏ: chèn lặp, không đệ quy
    while (*cur) {
        int c = cmp(k, isbn, **cur);
        if (c == 0) return false;
        cur = c < 0 ? &(*cur)->left : &(*cur)->right;
    }
    *cur = new Node(k, isbn);
    ++size_;
    return true;
}

bool BSTTitle::remove(const std::string& title, const std::string& isbn) {
    bool removed = false;
    root_ = removeRec(root_, Utils::toLower(title), isbn, removed);
    if (removed) --size_;
    return removed;
}

bool BSTTitle::containsTitle(const std::string& title) const {
    std::string k = Utils::toLower(title);
    const Node* n = root_;
    while (n) {
        int c = k.compare(n->key);
        if (c == 0) return true;
        n = c < 0 ? n->left : n->right;
    }
    return false;
}

void BSTTitle::inorder(const std::function<void(const std::string&)>& visit) const {
    inorderRec(root_, visit);
}

void BSTTitle::clear() {
    destroy(root_);
    root_ = nullptr;
    size_ = 0;
}

int BSTTitle::height() const { return heightRec(root_); }
