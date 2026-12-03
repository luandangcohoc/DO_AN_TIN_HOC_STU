#pragma once
// Graph.h - Đồ thị vô hướng (danh sách kề). Mỗi đỉnh = 1 cuốn sách, cạnh nối 2 sách cùng thể loại.
// Gợi ý sách cùng thể loại bằng BFS / DFS.
#include <string>
#include <unordered_map>
#include <vector>

class Graph {
public:
    void clear();
    void addBook(const std::string& isbn, const std::string& genre);   // thêm đỉnh + cạnh
    bool contains(const std::string& isbn) const { return index_.count(isbn) != 0; }
    size_t vertexCount() const { return ids_.size(); }
    size_t edgeCount() const { return edges_; }

    // Trả về tối đa maxResults ISBN (không gồm chính isbn) theo thứ tự duyệt.
    std::vector<std::string> bfs(const std::string& isbn, size_t maxResults) const;
    std::vector<std::string> dfs(const std::string& isbn, size_t maxResults) const;

private:
    std::vector<std::string> ids_;                       // chỉ số đỉnh -> ISBN
    std::vector<std::vector<int>> adj_;                  // danh sách kề
    std::unordered_map<std::string, int> index_;         // ISBN -> chỉ số đỉnh
    std::unordered_map<std::string, int> lastOfGenre_;   // thể loại -> đỉnh thêm gần nhất
    size_t edges_ = 0;
};
