// solver/BFSSolver.cpp
#include "BFSSolver.h"
#include <queue>
#include <vector>
#include <utility>

// Solve the given maze using breadth-first search
// Returns a vector of coordinates representing the path from start to end
std::vector<std::pair<int, int>> BFSSolver::solve(const Maze& maze) {
    // Get maze dimensions and grid structure
    int width = maze.getWidth();
    int height = maze.getHeight();
    const auto& grid = maze.getGrid();

    // Reset the stats counter
    stats.visitedCells = 0;

    // Track visited cells to avoid cycles
    std::vector<std::vector<bool>> visited(height, std::vector<bool>(width, false));
    
    // Use a parent matrix to reconstruct the path
    std::vector<std::vector<std::pair<int, int>>> parent(height, std::vector<std::pair<int, int>>(width, {-1, -1}));
    
    // Queue for BFS: stores pairs of (x, y) coordinates
    std::queue<std::pair<int, int>> queue;
    
    // Start from the top-left corner (0, 0)
    queue.push({0, 0});
    visited[0][0] = true;
    stats.visitedCells++; // Count the start cell as visited
    
    // Directions: up, down, left, right
    std::vector<std::pair<int, int>> directions = {
        {0, -1},  // up
        {0, 1},   // down
        {-1, 0},  // left
        {1, 0}    // right
    };
    
    // Flag to indicate if the end is reached
    bool found = false;
    
    // Perform BFS
    while (!queue.empty() && !found) {
        auto [x, y] = queue.front();
        queue.pop();
        
        // Check if we've reached the goal (bottom-right corner)
        if (x == width - 1 && y == height - 1) {
            found = true;
            break;
        }
        
        // Explore all four directions where there is no wall and not visited
        for (const auto& [dx, dy] : directions) {
            int nx = x + dx;
            int ny = y + dy;
            
            // Check bounds, visited status, and wall presence
            if (nx >= 0 && nx < width && ny >= 0 && ny < height && !visited[ny][nx]) {
                bool canMove = true;
                if (dx == 1 && grid[y][x].right) canMove = false;     // Moving right
                if (dx == -1 && grid[y][x].left) canMove = false;     // Moving left
                if (dy == 1 && grid[y][x].bottom) canMove = false;    // Moving down
                if (dy == -1 && grid[y][x].top) canMove = false;      // Moving up
                
                if (canMove) {
                    visited[ny][nx] = true;
                    stats.visitedCells++; // Increment visited cells counter
                    parent[ny][nx] = {x, y};
                    queue.push({nx, ny});
                }
            }
        }
    }
    
    // Reconstruct the path if the end was found
    std::vector<std::pair<int, int>> path;
    if (found) {
        std::pair<int, int> current = {width - 1, height - 1};
        while (current != std::make_pair(-1, -1)) {
            path.push_back(current);
            current = parent[current.second][current.first];
        }
        std::reverse(path.begin(), path.end());
    }
    
    // Return the found path (empty if no solution exists)
    return path;
}