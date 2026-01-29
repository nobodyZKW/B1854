// AStarSolver.h
// Header file for the AStarSolver class

#pragma once
#include "Solver.h"

class AStarSolver : public Solver {
public:
    std::vector<std::pair<int, int>> solve(const Maze& maze) override;
};
