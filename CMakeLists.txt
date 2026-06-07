cmake_minimum_required(VERSION 3.10)
project(StrategyGame CXX)

# PL CONCEPT: Compilation / Build Systems
# Standardizing the C++ compiler standard to C++17 for portability and modern features.
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Source files list for the Strategy Game executable
add_executable(StrategyGame
    src/main.cpp
    src/Resources.cpp
    src/Unit.cpp
    src/Warrior.cpp
    src/Archer.cpp
    src/UnitList.cpp
    src/GameEngine.cpp
)
