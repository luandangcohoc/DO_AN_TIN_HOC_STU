#pragma once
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
    std::vector<std::string> autocomplete(const std::string& prefix, size_t maxResults) const;
    void clear();
    size_t nodeCount() const { return nodes_; }

private:
    struct Node {
        Node* child[256];                               
        std::vector<std::string> isbns;          
        Node();
    };
    Node* root_;
    size_t nodes_ = 1;

    static void destroy(Node* n);
    void collect(const Node* n, std::vector<std::string>& out, size_t maxResults) const;
};
