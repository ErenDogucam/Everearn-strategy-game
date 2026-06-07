#include "GameEngine.h"
#include "Warrior.h"
#include "Archer.h"
#include "Exceptions.h"
#include <iostream>
#include <cstdlib>

#define ANSI_CYAN    "\033[1;36m"
#define ANSI_GREEN   "\033[1;32m"
#define ANSI_RED     "\033[1;31m"
#define ANSI_YELLOW  "\033[1;33m"
#define ANSI_MAGENTA "\033[1;35m"
#define ANSI_RESET   "\033[0m"
#define ANSI_BOLD    "\033[1m"

// PL CONCEPT: Scope and Environment - Class-level static variable definition representing global lifetime.
int GameEngine::warriorCount = 0;
int GameEngine::archerCount = 0;

// PL CONCEPT: Functions / Procedures - Constructor setup and initialization logic.
GameEngine::GameEngine() : playerResources(100, 100), gatherLimitRemaining(3) {
    outpostsConquered[0] = false;
    outpostsConquered[1] = false;
    outpostsConquered[2] = false;

    // PL CONCEPT: Scope and Environment - Local variables r, c inside localized block scopes.
    for (int i = 0; i < 3; ++i) {
        bool valid = false;
        while (!valid) {
            int r = std::rand() % 7;
            int c = std::rand() % 7;
            
            if (r == 3 && c == 3) continue;

            bool overlap = false;
            for (int j = 0; j < i; ++j) {
                if (outpostRow[j] == r && outpostCol[j] == c) {
                    overlap = true;
                    break;
                }
            }

            if (!overlap) {
                outpostRow[i] = r;
                outpostCol[i] = c;
                valid = true;
            }
        }
    }

    outpostPowers[0] = std::rand() % (45 - 20 + 1) + 20;
    outpostGoldRewards[0] = std::rand() % (100 - 60 + 1) + 60;
    outpostWoodRewards[0] = std::rand() % (70 - 40 + 1) + 40;

    outpostPowers[1] = std::rand() % (95 - 60 + 1) + 60;
    outpostGoldRewards[1] = std::rand() % (200 - 140 + 1) + 140;
    outpostWoodRewards[1] = std::rand() % (130 - 80 + 1) + 80;

    outpostPowers[2] = std::rand() % (160 - 120 + 1) + 120;
    outpostGoldRewards[2] = std::rand() % (400 - 300 + 1) + 300;
    outpostWoodRewards[2] = std::rand() % (260 - 180 + 1) + 180;
}

// PL CONCEPT: Functions / Procedures - gatherResources procedure changes internal state resources.
void GameEngine::gatherResources() {
    if (gatherLimitRemaining <= 0) {
        // PL CONCEPT: Exception Handling - Throwing custom InvalidInputException when resources are depleted.
        throw InvalidInputException("Local forests and mines are completely depleted! You must attack and successfully conquer an enemy outpost to secure new resource territories and replenish your gather limit!");
    }

    gatherLimitRemaining--;

    // PL CONCEPT: Scope and Environment - Local automatic variables goldGained and woodGained exist temporarily on stack.
    int goldGained = (std::rand() % 41) + 15;
    int woodGained = (std::rand() % 31) + 10;

    // PL CONCEPT: Operator Overloading - Adding resources using overloaded '+' operator on Resources type.
    playerResources = playerResources + Resources(goldGained, woodGained);

    std::cout << ANSI_CYAN << "\n================ GATHER REPORT ================\n" << ANSI_RESET;
    std::cout << "   Successfully gathered resources!\n";
    std::cout << "   + Gold Gained: " << ANSI_GREEN << goldGained << ANSI_RESET << "\n";
    std::cout << "   + Wood Gained: " << ANSI_GREEN << woodGained << ANSI_RESET << "\n";
    std::cout << "   --------------------------------------------\n";
    std::cout << "   Current Resources -> Gold: " << ANSI_GREEN << playerResources.gold << ANSI_RESET 
              << " | Wood: " << ANSI_GREEN << playerResources.wood << ANSI_RESET << "\n";
    std::cout << ANSI_CYAN << "===============================================\n\n" << ANSI_RESET;
}

// PL CONCEPT: Functions / Procedures - trainUnit procedure manages training logic.
// PL CONCEPT: Scope and Environment - Local customName passed by constant reference.
void GameEngine::trainUnit(int choice, const std::string& customName) {
    if (choice != 1 && choice != 2) {
        // PL CONCEPT: Exception Handling - Throwing exception for illegal selection integers.
        throw InvalidInputException("Invalid Unit choice! Please select 1 for Warrior or 2 for Archer.");
    }

    if (choice == 1) {
        if (playerResources.gold < 50) {
            // PL CONCEPT: Exception Handling - Throwing exception when resources are insufficient.
            throw InsufficientResourcesException("Insufficient Resources: Warrior costs 50 Gold. You only have " + std::to_string(playerResources.gold) + " Gold.");
        }

        // PL CONCEPT: Operator Overloading - Deducting resource values via binary '-' operator.
        playerResources = playerResources - Resources(50, 0);

        // PL CONCEPT: Scope and Environment - Local variable finalName with automatic stack lifetime.
        std::string finalName = customName.empty() ? ("Warrior #" + std::to_string(++warriorCount)) : customName;
        // PL CONCEPT: Dynamic Memory / Heap Usage - Allocating derived class Warrior dynamically on the heap using new.
        Unit* newWarrior = new Warrior(finalName);

        playerArmy.append(newWarrior);

        std::cout << "\n" << ANSI_GREEN << "   Successfully trained Warrior: " << finalName << "!" << ANSI_RESET << "\n";
    }
    else if (choice == 2) {
        if (playerResources.gold < 30 || playerResources.wood < 20) {
            throw InsufficientResourcesException("Insufficient Resources: Archer costs 30 Gold & 20 Wood. You have Gold: " 
                + std::to_string(playerResources.gold) + ", Wood: " + std::to_string(playerResources.wood) + ".");
        }

        playerResources = playerResources - Resources(30, 20);

        std::string finalName = customName.empty() ? ("Archer #" + std::to_string(++archerCount)) : customName;
        // PL CONCEPT: Dynamic Memory / Heap Usage - Allocating derived class Archer dynamically on the heap using new.
        Unit* newArcher = new Archer(finalName);
        playerArmy.append(newArcher);

        std::cout << "\n" << ANSI_GREEN << "   Successfully trained Archer: " << finalName << "!" << ANSI_RESET << "\n";
    }
}

void GameEngine::viewArmy() const {
    std::cout << ANSI_CYAN << "\n================= YOUR ARMY ==================\n" << ANSI_RESET;
    std::cout << "   Resources -> Gold: " << ANSI_GREEN << playerResources.gold << ANSI_RESET 
              << " | Wood: " << ANSI_GREEN << playerResources.wood << ANSI_RESET 
              << " | Total Army Power: " << ANSI_MAGENTA << playerArmy.getTotalPower() << ANSI_RESET << "\n";
    std::cout << "   Active Military Units:\n";
    playerArmy.printAll();
    std::cout << "   --------------------------------------------\n";
    std::cout << "   Total Active Army Power: " << ANSI_CYAN << playerArmy.getTotalPower() << ANSI_RESET << "\n";
    std::cout << ANSI_CYAN << "===============================================\n\n" << ANSI_RESET;
}

// PL CONCEPT: Functions / Procedures - battleOutpost procedure handles battle state updates.
void GameEngine::battleOutpost(int choice) {
    if (choice < 1 || choice > 3) {
        // PL CONCEPT: Exception Handling - Invalid out-of-bounds input throws exception.
        throw InvalidInputException("Invalid outpost choice! Please choose outpost 1, 2, or 3.");
    }

    // PL CONCEPT: Scope and Environment - Local automatic stack variables index, armySize.
    int idx = choice - 1;
    if (outpostsConquered[idx]) {
        throw InvalidInputException("Outpost " + std::to_string(choice) + " has already been conquered!");
    }

    int armySize = playerArmy.getSize();
    if (armySize == 0) {
        throw InvalidInputException("Cannot battle! You have no military units in your army. Train units first.");
    }

    int playerPower = playerArmy.getTotalPower();
    int enemyPower = outpostPowers[idx];

    std::cout << ANSI_CYAN << "\n================ BATTLE OUTPOST " << choice << " ===============\n" << ANSI_RESET;
    std::cout << "   Target Outpost: Outpost " << choice << " (Power: " << enemyPower << ")\n";
    std::cout << "   Your Total Army Power: " << ANSI_CYAN << playerPower << ANSI_RESET << "\n";
    std::cout << "   Enemy Outpost Defense Power: " << ANSI_RED << enemyPower << ANSI_RESET << "\n";
    std::cout << "   --------------------------------------------\n";

    if (playerPower > enemyPower) {
        outpostsConquered[idx] = true;
        gatherLimitRemaining = 3;
        int goldReward = outpostGoldRewards[idx];
        int woodReward = outpostWoodRewards[idx];
        playerResources = playerResources + Resources(goldReward, woodReward);

        std::cout << ANSI_GREEN << "   VICTORY! Your forces overran Outpost " << choice << ".\n" << ANSI_RESET;
        std::cout << "   Rewards Gained: +" << ANSI_GREEN << goldReward << " Gold" << ANSI_RESET << ", +" << ANSI_GREEN << woodReward << " Wood" << ANSI_RESET << ".\n";

        if ((std::rand() % 100) < 40) {
            std::cout << ANSI_RED << "   Casualties during battle skirmish:\n" << ANSI_RESET;
            playerArmy.removeRandomUnit();
        } else {
            std::cout << ANSI_GREEN << "   Miraculously, no casualties were sustained!\n" << ANSI_RESET;
        }
    } 
    else {
        std::cout << ANSI_RED << "   DEFEAT! Your forces were overwhelmed and forced to retreat.\n" << ANSI_RESET;
        
        int casualtiesCount = (armySize + 1) / 2;
        std::cout << ANSI_RED << "   Casualties during retreat (losing " << casualtiesCount << " unit(s)):\n" << ANSI_RESET;
        for (int i = 0; i < casualtiesCount; ++i) {
            playerArmy.removeRandomUnit();
        }
        std::cout << "   No resources were gained from the failed raid.\n";
    }
    std::cout << ANSI_CYAN << "===============================================\n\n" << ANSI_RESET;
}

void GameEngine::drawMap() const {
    std::cout << ANSI_CYAN << "==================== MAP ======================\n" << ANSI_RESET;
    for (int r = 0; r < 7; ++r) {
        std::cout << "             ";
        for (int c = 0; c < 7; ++c) {
            if (r == 3 && c == 3) {
                std::cout << ANSI_CYAN << "[P]" << ANSI_RESET;
            } else if (r == outpostRow[0] && c == outpostCol[0]) {
                if (outpostsConquered[0]) {
                    std::cout << ANSI_GREEN << "[F]" << ANSI_RESET;
                } else {
                    std::cout << ANSI_RED << "[1]" << ANSI_RESET;
                }
            } else if (r == outpostRow[1] && c == outpostCol[1]) {
                if (outpostsConquered[1]) {
                    std::cout << ANSI_GREEN << "[F]" << ANSI_RESET;
                } else {
                    std::cout << ANSI_RED << "[2]" << ANSI_RESET;
                }
            } else if (r == outpostRow[2] && c == outpostCol[2]) {
                if (outpostsConquered[2]) {
                    std::cout << ANSI_GREEN << "[F]" << ANSI_RESET;
                } else {
                    std::cout << ANSI_RED << "[3]" << ANSI_RESET;
                }
            } else {
                std::cout << " . ";
            }
        }
        std::cout << "\n";
    }
    std::cout << ANSI_CYAN << "===============================================\n" << ANSI_RESET;
}

bool GameEngine::isOutpostConquered(int index) const {
    if (index < 1 || index > 3) return false;
    return outpostsConquered[index - 1];
}

bool GameEngine::allOutpostsConquered() const {
    return outpostsConquered[0] && outpostsConquered[1] && outpostsConquered[2];
}

Resources GameEngine::getResources() const {
    return playerResources;
}

int GameEngine::getArmySize() const {
    return playerArmy.getSize();
}

int GameEngine::getTotalArmyPower() const {
    return playerArmy.getTotalPower();
}

int GameEngine::getGatherLimitRemaining() const {
    return gatherLimitRemaining;
}

int GameEngine::getOutpostPower(int index) const {
    if (index < 1 || index > 3) return 0;
    return outpostPowers[index - 1];
}

int GameEngine::getOutpostGoldReward(int index) const {
    if (index < 1 || index > 3) return 0;
    return outpostGoldRewards[index - 1];
}

int GameEngine::getOutpostWoodReward(int index) const {
    if (index < 1 || index > 3) return 0;
    return outpostWoodRewards[index - 1];
}

// PL CONCEPT: Functions / Procedures - dismissUnit procedure handles unit dismissal refunds.
void GameEngine::dismissUnit(int choice) {
    if (choice != 1 && choice != 2) {
        throw InvalidInputException("Invalid dismissal unit choice! Select 1 for Warrior or 2 for Archer.");
    }

    if (choice == 1) {
        bool success = playerArmy.removeUnitByType("Warrior");
        if (!success) {
            throw InvalidInputException("Dismissal Failed: You do not have any Warriors in your army!");
        }

        playerResources = playerResources + Resources(25, 0);
        std::cout << ANSI_GREEN << "\n   Successfully dismissed Warrior! Refunded: +25 Gold." << ANSI_RESET << "\n";
    }
    else if (choice == 2) {
        bool success = playerArmy.removeUnitByType("Archer");
        if (!success) {
            throw InvalidInputException("Dismissal Failed: You do not have any Archers in your army!");
        }

        playerResources = playerResources + Resources(15, 10);
        std::cout << ANSI_GREEN << "\n   Successfully dismissed Archer! Refunded: +15 Gold, +10 Wood." << ANSI_RESET << "\n";
    }
}

int GameEngine::getWeakestRemainingOutpostPower() const {
    int minPower = 999999;
    bool found = false;
    for (int i = 0; i < 3; ++i) {
        if (!outpostsConquered[i]) {
            if (outpostPowers[i] < minPower) {
                minPower = outpostPowers[i];
                found = true;
            }
        }
    }
    return found ? minPower : -1;
}

bool GameEngine::checkDefeatCondition() const {
    if (gatherLimitRemaining > 0) {
        return false;
    }

    if (playerResources.gold >= 30 && playerResources.wood >= 20) {
        return false;
    }

    int weakestPower = getWeakestRemainingOutpostPower();
    if (weakestPower == -1) {
        return false;
    }

    if (playerArmy.getTotalPower() >= weakestPower) {
        return false;
    }

    return true;
}
