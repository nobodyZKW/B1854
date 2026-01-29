// solver/AStarSolver.cpp
#include "AStarSolver.h"
#include <queue>
#include <vector>
#include <utility>
#include <algorithm>
#include <limits>
#include <cstdlib>

// Solve the given maze using A* search with Manhattan distance heuristic
// Returns a vector of coordinates representing the path from start to end
std::vector<std::pair<int, int>> AStarSolver::solve(const Maze& maze) {
    // Get maze dimensions and grid structure
    int width = maze.getWidth();
    int height = maze.getHeight();
    const auto& grid = maze.getGrid();

    // Reset the stats counter
    stats.visitedCells = 0;

    // Start and goal coordinates
    const std::pair<int, int> start = {0, 0};
    const std::pair<int, int> goal = {width - 1, height - 1};

    // Heuristic: Manhattan distance to the goal
    auto heuristic = [&](int x, int y) {
        return std::abs(goal.first - x) + std::abs(goal.second - y);
    };

    // gScore holds the best-known cost from start to each cell
    const int INF = std::numeric_limits<int>::max();
    std::vector<std::vector<int>> gScore(height, std::vector<int>(width, INF));

    // Parent matrix for path reconstruction
    std::vector<std::vector<std::pair<int, int>>> parent(height,
        std::vector<std::pair<int, int>>(width, {-1, -1}));

    // Closed set to avoid re-expanding nodes
    std::vector<std::vector<bool>> closed(height, std::vector<bool>(width, false));

    // Priority queue ordered by lowest f = g + h
    struct Node {
        int f;
        int g;
        int x;
        int y;
    };

    struct Compare {
        bool operator()(const Node& a, const Node& b) const {
            return a.f > b.f; // min-heap by f-score
        }
    };

    std::priority_queue<Node, std::vector<Node>, Compare> open;

    // Initialize the start node
    gScore[start.second][start.first] = 0;
    open.push({heuristic(start.first, start.second), 0, start.first, start.second});

    // Movement directions: up, down, left, right
    std::vector<std::pair<int, int>> directions = {
        {0, -1},  // up
        {0, 1},   // down
        {-1, 0},  // left
        {1, 0}    // right
    };

    bool found = false;

    while (!open.empty()) {
        Node current = open.top();
        open.pop();

        int x = current.x;
        int y = current.y;

        // Skip if already expanded
        if (closed[y][x]) continue;
        closed[y][x] = true;
        stats.visitedCells++; // Count each expanded cell

        // Goal reached
        if (x == goal.first && y == goal.second) {
            found = true;
            break;
        }

        // Explore neighbors
        for (const auto& [dx, dy] : directions) {
            int nx = x + dx;
            int ny = y + dy;

            // Check bounds
            if (nx < 0 || nx >= width || ny < 0 || ny >= height) continue;

            // Check if movement is blocked by a wall
            bool canMove = true;
            if (dx == 1 && grid[y][x].right) canMove = false;   // Right wall blocks right move
            if (dx == -1 && grid[y][x].left) canMove = false;   // Left wall blocks left move
            if (dy == 1 && grid[y][x].bottom) canMove = false;  // Bottom wall blocks downward move
            if (dy == -1 && grid[y][x].top) canMove = false;    // Top wall blocks upward move
            if (!canMove) continue;

            // If already closed, no need to relax
            if (closed[ny][nx]) continue;

            // All edges have weight 1
            int tentativeG = gScore[y][x] + 1;
            if (tentativeG < gScore[ny][nx]) {
                gScore[ny][nx] = tentativeG;
                parent[ny][nx] = {x, y};
                int f = tentativeG + heuristic(nx, ny);
                open.push({f, tentativeG, nx, ny});
            }
        }
    }

    // Reconstruct the path if the end was found
    std::vector<std::pair<int, int>> path;
    if (found) {
        std::pair<int, int> current = goal;
        while (current != std::make_pair(-1, -1)) {
            path.push_back(current);
            current = parent[current.second][current.first];
        }
        std::reverse(path.begin(), path.end());
    }

    // Return the found path (empty if no solution exists)
    return path;
}
