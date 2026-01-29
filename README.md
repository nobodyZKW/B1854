Maze Generator and Solver (C++)

This is a modular, open-source C++ project that generates a maze using recursive backtracking and solves it using Depth-First Search (DFS). The maze is printed in ASCII format with a visualized solution path.

-----------------------
Project Structure
-----------------------
maze/
├── main.cpp
├── graph/
│   ├── Maze.h
│   └── Maze.cpp
├── solver/
│   ├── Solver.h
│   ├── DFSSolver.h
│   └── DFSSolver.cpp
├── CMakeLists.txt
└── README.md

-----------------------
Environment Setup
-----------------------
Requirements:
- C++17-compatible compiler
- CMake (3.10 or newer)
- (Optional) Visual Studio Code with CMake and C++ extensions

-----------------------
Build Instructions
-----------------------
1. Open a terminal or command prompt
2. Navigate to the project root directory
3. Run the following commands:

   mkdir build
   cd build
   cmake ..
   cmake --build .

4. After building, run the executable:

   On Windows:
     cd Debug
     Maze.exe

   On macOS/Linux:
     ./Maze

-----------------------
Features
-----------------------
- Generates a perfect maze using recursive backtracking
- Solves the maze using depth-first search (DFS)
- Prints the maze with:
    S = Start
    E = End
    . = Path

-----------------------
Future Improvements
-----------------------
- BFS and A* solvers
- Maze animation in console
- File export of maze and solution
- Adjustable maze difficulty/size

-----------------------
License
-----------------------
This project is 100% open source and licensed under the MIT License.
You are free to use, modify, and distribute it for personal or commercial use.

See LICENSE for details.
