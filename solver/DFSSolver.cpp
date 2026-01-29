// solver/DFSSolver.cpp
#include "DFSSolver.h"
#include <functional>

std::vector<std::pair<int, int>> DFSSolver::solve(const Maze& maze) {
    // Get maze dimensions and grid structure
    int width = maze.getWidth();
    int height = maze.getHeight();
    const auto& grid = maze.getGrid();

    // Initialize the path vector to store the solution
    std::vector<std::pair<int, int>> path;
    
    // Track visited cells to avoid cycles
    std::vector<std::vector<bool>> visited(height, std::vector<bool>(width, false));

    // Reset the stats counter
    stats.visitedCells = 0;

    // Define a recursive lambda function for the DFS algorithm
    std::function<bool(int, int)> dfs = [&](int x, int y) -> bool {
        // Check if current position is out of bounds or already visited
        if (x < 0 || x >= width || y < 0 || y >= height || visited[y][x]) return false;
        
        // Mark current cell as visited and add to path
        visited[y][x] = true;
        path.emplace_back(x, y);
        
        // Increment the visited cells counter
        stats.visitedCells++;

        // Check if we've reached the goal (bottom-right corner)
        if (x == width - 1 && y == height - 1) return true;

        // Try all four directions where there is no wall
        // If a direction leads to the goal, return true to propagate success
        if (!grid[y][x].top && dfs(x, y - 1)) return true;      // Try moving up
        if (!grid[y][x].bottom && dfs(x, y + 1)) return true;   // Try moving down
        if (!grid[y][x].left && dfs(x - 1, y)) return true;     // Try moving left
        if (!grid[y][x].right && dfs(x + 1, y)) return true;    // Try moving right

        // If no direction leads to the goal, backtrack by removing this cell from the path
        path.pop_back();
        return false;
    };

    // Start DFS from the top-left corner (0,0)
    dfs(0, 0);
    
    // Return the found path (empty if no solution exists)
    return path;
}