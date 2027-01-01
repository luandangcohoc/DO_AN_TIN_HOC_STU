#pragma once

#include <string>
#include <unordered_map>
#include <vector>

class Graph {
public:
    void clear();
    void addBook(const std::string& isbn, const std::string& genre);  
    bool contains(const std::string& isbn) const { return index_.count(isbn) != 0; }
    size_t vertexCount() const { return ids_.size(); }
    size_t edgeCount() const { return edges_; }

    
    std::vector<std::string> bfs(const std::string& isbn, size_t maxResults) const;
    std::vector<std::string> dfs(const std::string& isbn, size_t maxResults) const;

private:
    std::vector<std::string> ids_;                       
    std::vector<std::vector<int>> adj_;               
    std::unordered_map<std::string, int> index_;         
    std::unordered_map<std::string, int> lastOfGenre_;   
    size_t edges_ = 0;
};
