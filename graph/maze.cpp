// maze.cpp
// Implementation of the Maze class which generates and displays a maze using a depth-first search algorithm

#include "Maze.h"
#include <iostream>
#include <vector>
#include <random>
#include <algorithm>

// Constructor: Initialize a maze with specified width and height
Maze::Maze(int w, int h) : width(w), height(h) {
    grid.resize(height, std::vector<Cell>(width));
}

// Generate a new maze with specified dimensions
// This resets any existing maze and creates a new one
void Maze::generate(int w, int h) {
    width = w;
    height = h;
    // Initialize the grid with default cells (all walls intact)
    grid = std::vector<std::vector<Cell>>(height, std::vector<Cell>(width));

    // Start the maze generation algorithm from the top-left corner
    generateMazeDFS(0, 0);
}

// Recursive Depth-First Search algorithm for maze generation
// This creates a perfect maze (no loops, one path between any two points)
void Maze::generateMazeDFS(int x, int y) {
    // Mark current cell as visited
    grid[y][x].visited = true;

    // Define the four possible directions to move (up, down, left, right)
    std::vector<std::pair<int, int>> directions = {
        {0, -1},  // up
        {0, 1},   // down
        {-1, 0},  // left
        {1, 0}    // right
    };

    // Shuffle directions to ensure random maze generation
    std::random_device rd;
    std::mt19937 g(rd());
    std::shuffle(directions.begin(), directions.end(), g);

    // Try each direction in random order
    for (auto [dx, dy] : directions) {
        int nx = x + dx;  // Calculate new x-coordinate
        int ny = y + dy;  // Calculate new y-coordinate

        // Check if the new cell is within bounds and not yet visited
        if (nx >= 0 && nx < width && ny >= 0 && ny < height && !grid[ny][nx].visited) {
            // Remove walls between current cell and the neighbor we're moving to
            if (dx == 1) { grid[y][x].right = false; grid[ny][nx].left = false; }    // Moving right
            if (dx == -1) { grid[y][x].left = false; grid[ny][nx].right = false; }   // Moving left
            if (dy == 1) { grid[y][x].bottom = false; grid[ny][nx].top = false; }    // Moving down
            if (dy == -1) { grid[y][x].top = false; grid[ny][nx].bottom = false; }   // Moving up

            // Recursively continue maze generation from the new cell
            generateMazeDFS(nx, ny);
        }
    }
}

// Print the maze to the console, optionally highlighting a solution path
void Maze::print(const std::vector<std::pair<int, int>>& path) {
    // Create a grid of markers to show the path through the maze
    std::vector<std::vector<char>> markers(height, std::vector<char>(width, ' '));
    for (const auto& [x, y] : path) {
        if (x == 0 && y == 0)
            markers[y][x] = 'S';  // Mark start position
        else if (x == width - 1 && y == height - 1)
            markers[y][x] = 'E';  // Mark end position
        else
            markers[y][x] = '.';  // Mark path positions
    }

    // Print the top border of the maze
    std::cout << "+";
    for (int i = 0; i < width; ++i) std::cout << "--+";
    std::cout << "\n";

    // Print each row of the maze
    for (int y = 0; y < height; ++y) {
        // Print cell contents and vertical walls
        std::cout << "|";
        for (int x = 0; x < width; ++x) {
            std::cout << markers[y][x] << (grid[y][x].right ? " |" : "  ");
        }
        std::cout << "\n";

        // Print horizontal walls for this row
        std::cout << "+";
        for (int x = 0; x < width; ++x) {
            std::cout << (grid[y][x].bottom ? "--" : "  ") << "+";
        }
        std::cout << "\n";
    }
}