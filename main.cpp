// main.cpp
#include <iostream>
#include "graph/Maze.h"
#include "solver/DFSSolver.h"
#include "solver/BFSSolver.h"
#include "solver/BidirectionalSolver.h"
#include "solver/AStarSolver.h"

int main() {
    // Create and generate a maze
    Maze maze(0, 0);
    maze.generate(10, 10);
    
    // Solve using DFS
    std::cout << "Solving maze using Depth-First Search:" << std::endl;
    DFSSolver dfs;
    auto dfsPath = dfs.solve(maze);
    maze.print(dfsPath);
    std::cout << "DFS visited " << dfs.stats.visitedCells << " cells to find the solution." << std::endl;
    
    // Solve using BFS
    std::cout << "\nSolving maze using Breadth-First Search:" << std::endl;
    BFSSolver bfs;
    auto bfsPath = bfs.solve(maze);
    maze.print(bfsPath);
    std::cout << "BFS visited " << bfs.stats.visitedCells << " cells to find the solution." << std::endl;
    
    // Solve using Bidirectional Search
    std::cout << "\nSolving maze using Bidirectional Search:" << std::endl;
    BidirectionalSolver bidirectional;
    auto bidirectionalPath = bidirectional.solve(maze);
    maze.print(bidirectionalPath);
    std::cout << "Bidirectional Search visited " << bidirectional.stats.visitedCells << " cells to find the solution." << std::endl;

    // Solve using A* Search
    std::cout << "\nSolving maze using A* Search:" << std::endl;
    AStarSolver astar;
    auto astarPath = astar.solve(maze);
    maze.print(astarPath);
    std::cout << "A* Search visited " << astar.stats.visitedCells << " cells to find the solution." << std::endl;

    return 0;
}
