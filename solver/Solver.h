// solver/Solver.h

#pragma once
#include <vector>
#include <utility>
#include "../graph/Maze.h"
#include "SolveStats.h"

class Solver {
public:
    virtual ~Solver() {}
    virtual std::vector<std::pair<int, int>> solve(const Maze& maze) = 0;
    SolveStats stats;
};