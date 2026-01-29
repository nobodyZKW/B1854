// solver/DFSSolver.h
#pragma once
#include "Solver.h"

class DFSSolver : public Solver {
public:
    std::vector<std::pair<int, int>> solve(const Maze& maze) override;
};