// solver/BidirectionalSolver.cpp
#include "BidirectionalSolver.h"
#include <queue>
#include <unordered_map>
#include <vector>
#include <utility>
#include <algorithm>

// Define a shorthand alias for a 2D coordinate (x, y)
using Coord = std::pair<int, int>;

// Main pathfinding function using bidirectional breadth-first search (BFS)
std::vector<std::pair<int, int>> BidirectionalSolver::solve(const Maze& maze) {
    int width = maze.getWidth();
    int height = maze.getHeight();
    const auto& grid = maze.getGrid(); // Access the grid (2D vector of maze cells)

    // Reset the stats counter
    stats.visitedCells = 0;

    // Queues for BFS starting from the start and the end points
    std::queue<Coord> qStart, qEnd;

    // Maps to store the parent of each visited cell for path reconstruction
    // The key is a flattened 2D index: y * width + x
    std::unordered_map<int, Coord> parentStart, parentEnd;

    // 2D visited flags for both directions to prevent revisiting cells
    std::vector<std::vector<bool>> visitedStart(height, std::vector<bool>(width, false));
    std::vector<std::vector<bool>> visitedEnd(height, std::vector<bool>(width, false));

    // Lambda to compute a unique 1D index from (x, y)
    auto index = [width](int x, int y) {
        return y * width + x;
    };

    // Define start and end coordinates
    Coord start = {0, 0};
    Coord end = {width - 1, height - 1};

    // Initialize BFS from start
    qStart.push(start);
    visitedStart[start.second][start.first] = true;
    stats.visitedCells++; // Count the start cell

    // Initialize BFS from end
    qEnd.push(end);
    visitedEnd[end.second][end.first] = true;
    stats.visitedCells++; // Count the end cell

    // Define the four possible movement directions: up, down, left, right
    std::vector<Coord> directions = {
        {0, -1}, // up
        {0, 1},  // down
        {-1, 0}, // left
        {1, 0}   // right
    };

    // This will store the point where both searches meet
    Coord meetingPoint = {-1, -1};
    bool found = false;

    // Perform bidirectional BFS until paths meet or one queue runs out
    while (!qStart.empty() && !qEnd.empty() && !found) {
        // Lambda to expand the current frontier of BFS in one direction
        auto expand = [&](std::queue<Coord>& q,
                          std::vector<std::vector<bool>>& visitedThis,
                          std::vector<std::vector<bool>>& visitedOther,
                          std::unordered_map<int, Coord>& parent,
                          bool& found,
                          Coord& meetingPoint,
                          bool fromStart) {
            if (q.empty()) return; // Nothing to expand

            Coord current = q.front(); // Get the front of the queue
            q.pop(); // Remove it from the queue

            int x = current.first;
            int y = current.second;

            // Try all 4 possible movement directions
            for (const auto& [dx, dy] : directions) {
                int nx = x + dx;
                int ny = y + dy;

                // Skip if out of bounds
                if (nx < 0 || nx >= width || ny < 0 || ny >= height) continue;
                // Skip if already visited in this direction
                if (visitedThis[ny][nx]) continue;

                // Check if movement is blocked by a wall
                bool canMove = true;
                if (dx == 1 && grid[y][x].right) canMove = false;   // Right wall blocks right move
                if (dx == -1 && grid[y][x].left) canMove = false;   // Left wall blocks left move
                if (dy == 1 && grid[y][x].bottom) canMove = false;  // Bottom wall blocks downward move
                if (dy == -1 && grid[y][x].top) canMove = false;    // Top wall blocks upward move

                if (!canMove) continue;

                // Mark the neighbor as visited and store the parent for path reconstruction
                visitedThis[ny][nx] = true;
                stats.visitedCells++; // Increment visited cells counter
                parent[index(nx, ny)] = current;

                Coord next = {nx, ny};
                q.push(next); // Add the neighbor to the queue

                // If the other BFS already visited this cell, we found a meeting point
                if (visitedOther[ny][nx]) {
                    found = true;
                    meetingPoint = next;
                    return;
                }
            }
        };

        // Expand one level from each frontier (start and end)
        expand(qStart, visitedStart, visitedEnd, parentStart, found, meetingPoint, true);
        expand(qEnd, visitedEnd, visitedStart, parentEnd, found, meetingPoint, false);
    }

    std::vector<Coord> path;

    // If a meeting point was found, reconstruct the full path
    if (found) {
        // Reconstruct path from meeting point back to the start
        Coord cur = meetingPoint;
        while (cur != start) {
            path.push_back(cur);
            cur = parentStart[index(cur.first, cur.second)];
        }
        path.push_back(start);
        std::reverse(path.begin(), path.end()); // Now the first half is in correct order

        // Reconstruct path from meeting point to the end
        cur = parentEnd[index(meetingPoint.first, meetingPoint.second)];
        while (cur != end) {
            path.push_back(cur);
            cur = parentEnd[index(cur.first, cur.second)];
        }
        path.push_back(end);
    }

    // Return the found path (empty if no solution exists)
    return path;
}