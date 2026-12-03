#include "Graph.h"
#include <queue>
#include <stack>

void Graph::clear() {
    ids_.clear();
    adj_.clear();
    index_.clear();
    lastOfGenre_.clear();
    edges_ = 0;
}

// Nối sách mới với sách cùng thể loại được thêm trước đó -> mỗi thể loại là 1 "chuỗi" liên thông.
// (Dùng chuỗi thay vì đồ thị đầy đủ để số cạnh chỉ O(n) thay vì O(n^2).)
void Graph::addBook(const std::string& isbn, const std::string& genre) {
    if (index_.count(isbn)) return;
    int v = static_cast<int>(ids_.size());
    ids_.push_back(isbn);
    adj_.emplace_back();
    index_[isbn] = v;

    auto it = lastOfGenre_.find(genre);
    if (it != lastOfGenre_.end()) {
        int u = it->second;
        adj_[u].push_back(v);
        adj_[v].push_back(u);
        ++edges_;
    }
    lastOfGenre_[genre] = v;
}

std::vector<std::string> Graph::bfs(const std::string& isbn, size_t maxResults) const {
    std::vector<std::string> result;
    auto it = index_.find(isbn);
    if (it == index_.end()) return result;

    std::vector<bool> visited(ids_.size(), false);
    std::queue<int> q;
    q.push(it->second);
    visited[it->second] = true;
    while (!q.empty() && result.size() < maxResults) {
        int u = q.front();
        q.pop();
        if (u != it->second) result.push_back(ids_[u]);
        for (int v : adj_[u])
            if (!visited[v]) {
                visited[v] = true;
                q.push(v);
            }
    }
    return result;
}

std::vector<std::string> Graph::dfs(const std::string& isbn, size_t maxResults) const {
    std::vector<std::string> result;
    auto it = index_.find(isbn);
    if (it == index_.end()) return result;

    std::vector<bool> visited(ids_.size(), false);
    std::stack<int> st;
    st.push(it->second);
    while (!st.empty() && result.size() < maxResults) {
        int u = st.top();
        st.pop();
        if (visited[u]) continue;
        visited[u] = true;
        if (u != it->second) result.push_back(ids_[u]);
        for (int v : adj_[u])
            if (!visited[v]) st.push(v);
    }
    return result;
}
