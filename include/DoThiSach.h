#ifndef DO_THI_SACH_H
#define DO_THI_SACH_H

#include "MoHinhDuLieu.h"
#include <vector>
#include <string>

class BookGraph
{
private:
    std::vector<Book> vertices;
    std::vector<std::vector<int> > adjacency;
    int findIndex(const std::string& isbn) const;

public:
    void build(const std::vector<Book>& books);
    std::vector<Book> bfs(const std::string& startIsbn) const;
    std::vector<Book> dfs(const std::string& startIsbn) const;
};

#endif
