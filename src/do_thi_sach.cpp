#include "DoThiSach.h"
#include <queue>

int BookGraph::findIndex(const std::string& isbn) const
{
    for (std::size_t i = 0; i < vertices.size(); ++i)
        if (vertices[i].isbn == isbn) return static_cast<int>(i);
    return -1;
}

// Tao canh giua hai sach cung the loai (do thi vo huong).
void BookGraph::build(const std::vector<Book>& books)
{
    vertices = books;
    adjacency.assign(vertices.size(), std::vector<int>());
    for (std::size_t i = 0; i < vertices.size(); ++i)
        for (std::size_t j = i + 1; j < vertices.size(); ++j)
            if (!vertices[i].genre.empty() &&
                vertices[i].genre == vertices[j].genre)
            {
                adjacency[i].push_back(static_cast<int>(j));
                adjacency[j].push_back(static_cast<int>(i));
            }
}

std::vector<Book> BookGraph::bfs(const std::string& startIsbn) const
{
    std::vector<Book> result;
    int start = findIndex(startIsbn);
    if (start < 0) return result;
    std::vector<bool> visited(vertices.size(), false);
    std::queue<int> q;
    visited[start] = true;
    q.push(start);
    while (!q.empty())
    {
        int u = q.front(); q.pop();
        if (u != start) result.push_back(vertices[u]);
        for (std::size_t i = 0; i < adjacency[u].size(); ++i)
        {
            int v = adjacency[u][i];
            if (!visited[v]) { visited[v] = true; q.push(v); }
        }
    }
    return result;
}

std::vector<Book> BookGraph::dfs(const std::string& startIsbn) const
{
    std::vector<Book> result;
    int start = findIndex(startIsbn);
    if (start < 0) return result;
    std::vector<bool> visited(vertices.size(), false);
    std::vector<int> stack(1, start);
    visited[start] = true;
    while (!stack.empty())
    {
        int u = stack.back(); stack.pop_back();
        if (u != start) result.push_back(vertices[u]);
        // Dao nguoc de thu tu duyet gan voi thu tu danh sach ke.
        for (std::vector<int>::const_reverse_iterator it = adjacency[u].rbegin();
             it != adjacency[u].rend(); ++it)
            if (!visited[*it]) { visited[*it] = true; stack.push_back(*it); }
    }
    return result;
}
