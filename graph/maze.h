#pragma once
#include <vector>

struct Cell {
    bool visited = false;
    bool top = true, bottom = true, left = true, right = true;
};

class Maze {
public:
    Maze(int width, int height);
    int getWidth() const { return width; }
    int getHeight() const { return height; }
    const std::vector<std::vector<Cell>>& getGrid() const { return grid; }
    void generate(int w, int h);  // new: pass dimensions
    void print();  // existing default version
    void print(const std::vector<std::pair<int, int>>& path);  // new overload

private:
    int width, height;
    std::vector<std::vector<Cell>> grid;
    void generateMazeDFS(int x, int y);
};
