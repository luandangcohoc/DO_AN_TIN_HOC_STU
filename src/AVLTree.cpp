#include "AVLTree.h"
#include <algorithm>

namespace {
using Node = AVLTree::Node;

int h(const Node* n) { return n ? n->height : 0; }
void update(Node* n) { n->height = 1 + std::max(h(n->left), h(n->right)); }
int balanceFactor(const Node* n) { return h(n->left) - h(n->right); }

Node* rotateRight(Node* y) {
    Node* x = y->left;
    y->left = x->right;
    x->right = y;
    update(y);
    update(x);
    return x;
}

Node* rotateLeft(Node* x) {
    Node* y = x->right;
    x->right = y->left;
    y->left = x;
    update(x);
    update(y);
    return y;
}


Node* rebalance(Node* n) {
    update(n);
    int bf = balanceFactor(n);
    if (bf > 1) {                                       
        if (balanceFactor(n->left) < 0) n->left = rotateLeft(n->left);  
        return rotateRight(n);                                          
    }
    if (bf < -1) {                                           
        if (balanceFactor(n->right) > 0) n->right = rotateRight(n->right);
        return rotateLeft(n);                                            
    }
    return n;
}

Node* insertRec(Node* n, const Book& b, bool& inserted) {
    if (!n) {
        inserted = true;
        return new Node(b);
    }
    int c = b.isbn.compare(n->data.isbn);
    if (c < 0) n->left = insertRec(n->left, b, inserted);
    else if (c > 0) n->right = insertRec(n->right, b, inserted);
    else { inserted = false; return n; }                    
    return rebalance(n);
}

Node* removeRec(Node* n, const std::string& isbn, bool& removed) {
    if (!n) return nullptr;
    int c = isbn.compare(n->data.isbn);
    if (c < 0) n->left = removeRec(n->left, isbn, removed);
    else if (c > 0) n->right = removeRec(n->right, isbn, removed);
    else {
        removed = true;
        if (!n->left || !n->right) {                    
            Node* child = n->left ? n->left : n->right;
            delete n;
            return child;
        }
        Node* m = n->right;                                
        while (m->left) m = m->left;
        n->data = m->data;
        bool dummy = false;
        n->right = removeRec(n->right, m->data.isbn, dummy);
    }
    return rebalance(n);
}

void inorderRec(const Node* n, const std::function<void(const Book&)>& visit) {
    if (!n) return;
    inorderRec(n->left, visit);
    visit(n->data);
    inorderRec(n->right, visit);
}

void destroy(Node* n) {
    if (!n) return;
    destroy(n->left);
    destroy(n->right);
    delete n;
}

const Node* findNode(const Node* n, const std::string& isbn) {
    while (n) {
        int c = isbn.compare(n->data.isbn);
        if (c == 0) return n;
        n = c < 0 ? n->left : n->right;
    }
    return nullptr;
}
} 

bool AVLTree::insert(const Book& b) {
    bool inserted = false;
    root_ = insertRec(root_, b, inserted);
    if (inserted) ++size_;
    return inserted;
}

bool AVLTree::remove(const std::string& isbn) {
    bool removed = false;
    root_ = removeRec(root_, isbn, removed);
    if (removed) --size_;
    return removed;
}

Book* AVLTree::find(const std::string& isbn) {
    return const_cast<Book*>(static_cast<const AVLTree*>(this)->find(isbn));
}

const Book* AVLTree::find(const std::string& isbn) const {
    const Node* n = findNode(root_, isbn);
    return n ? &n->data : nullptr;
}

void AVLTree::inorder(const std::function<void(const Book&)>& visit) const { inorderRec(root_, visit); }

void AVLTree::clear() {
    destroy(root_);
    root_ = nullptr;
    size_ = 0;
}
