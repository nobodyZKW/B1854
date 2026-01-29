// BFSSolver.h
// Header file for the BFSSolver class

#pragma once
#include "Solver.h"

class BFSSolver : public Solver {
public:
    std::vector<std::pair<int, int>> solve(const Maze& maze) override;
};