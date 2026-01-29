#pragma once
#include "Solver.h"

class BidirectionalSolver : public Solver {
public:
    std::vector<std::pair<int, int>> solve(const Maze& maze) override;
};
