cmake_minimum_required(VERSION 3.10)
project(Maze)

set(CMAKE_CXX_STANDARD 17)

add_executable(Maze
    main.cpp
    graph/Maze.cpp
    solver/DFSSolver.cpp
    solver/BFSSolver.cpp
    solver/BidirectionalSolver.cpp
    solver/AStarSolver.cpp
)
