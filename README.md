# Everearn Strategy Game

A turn-based strategy game for the terminal, written in C++11 with no external libraries. You gather resources, train an army and try to conquer three enemy outposts on a randomly generated 7x7 map.

This is a learning project from June 2026 about core programming language concepts. The army is stored in a hand-written singly linked list instead of an STL container, to show manual memory management.

```
=================================================
             EVEREARN STRATEGY GAME
=================================================
==================== MAP ======================
              .  .  .  .  .  .  .
             [3] .  .  .  .  .  .
              .  .  .  .  .  .  .
             [2] .  . [P] .  .  .
              .  .  .  .  .  .  .
              .  .  .  . [1] .  .
              .  .  .  .  .  .  .
===============================================

  Resources -> Gold: 120 | Wood: 124 | Total Army Power: 0
  Army Stats -> Size: 0 | Gathers Left: 2/3
```

`P` is your base, `1`-`3` are enemy outposts, and a conquered outpost turns into `F`.

## Build and run

You need a compiler with C++11 support, such as GCC or MinGW.

```bash
g++ -std=c++11 -Wall -o StrategyGame src/main.cpp src/Resources.cpp src/Unit.cpp src/Warrior.cpp src/Archer.cpp src/UnitList.cpp src/GameEngine.cpp
```

Then start it with `.\StrategyGame.exe` on Windows or `./StrategyGame` on Linux and macOS.

You can also build with CMake 3.10 or newer:

```bash
cmake -S . -B build
cmake --build build
```

## How to play

You start with 100 gold and 100 wood. Each gather gives 15-55 gold and 10-40 wood, and you have three gathers until you conquer an outpost, which resets the limit.

| Unit | Cost | Power | Refund when dismissed |
|---|---|---|---|
| Warrior | 50 gold | 15 | 25 gold |
| Archer | 30 gold, 20 wood | 10 | 15 gold, 10 wood |

Outpost strength and rewards are random within these ranges:

| Outpost | Power | Gold reward | Wood reward |
|---|---|---|---|
| 1 | 20-45 | 60-100 | 40-70 |
| 2 | 60-95 | 140-200 | 80-130 |
| 3 | 120-160 | 300-400 | 180-260 |

- Your total army power must be higher than the outpost's power to win a battle.
- A victory has a 40% chance of costing you one unit. A defeat costs you half your army, rounded up.
- You win by conquering all three outposts. You lose when you have no gathers left, too few resources, and an army too weak for the weakest remaining outpost.

## Language concepts

Comments starting with `PL CONCEPT` mark where each concept appears in the code.

| Concept | Where to look |
|---|---|
| Heap allocation and manual deallocation | `UnitList.cpp`, `GameEngine.cpp` |
| Custom singly linked list | `UnitList.h`, `UnitList.cpp` |
| Abstract base class and dynamic dispatch | `Unit.h`, `Warrior.cpp`, `Archer.cpp` |
| Run-time type identification (`dynamic_cast`) | `UnitList::removeUnitByType` |
| Operator overloading | `Resources.h`, `Resources.cpp` |
| Custom exceptions | `Exceptions.h`, `main.cpp` |
| Scope and object lifetime | `GameEngine.cpp`, `main.cpp` |

## Project structure

```
src/
  main.cpp         Menus, input handling and the game loop
  GameEngine.*     Game state, battles, map and win/lose checks
  UnitList.*       Linked list that owns the army
  Unit.*           Abstract unit class
  Warrior.*        Warrior unit
  Archer.*         Archer unit
  Resources.*      Gold and wood, with + and - operators
  Exceptions.h     Custom exception classes
CMakeLists.txt
```
