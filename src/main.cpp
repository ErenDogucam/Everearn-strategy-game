#include "GameEngine.h"
#include "Exceptions.h"
#include <iostream>
#include <ctime>
#include <cstdlib>
#include <string>

#define ANSI_CYAN    "\033[1;36m"
#define ANSI_GREEN   "\033[1;32m"
#define ANSI_RED     "\033[1;31m"
#define ANSI_YELLOW  "\033[1;33m"
#define ANSI_MAGENTA "\033[1;35m"
#define ANSI_RESET   "\033[0m"
#define ANSI_BOLD    "\033[1m"

#ifdef _WIN32
#include <windows.h>
#ifndef ENABLE_VIRTUAL_TERMINAL_PROCESSING
#define ENABLE_VIRTUAL_TERMINAL_PROCESSING 0x0004
#endif
#endif

// PL CONCEPT: Functions / Procedures - Helper subroutine to configure terminal mode.
void enableVTMode() {
#ifdef _WIN32
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    if (hOut != INVALID_HANDLE_VALUE) {
        DWORD dwMode = 0;
        if (GetConsoleMode(hOut, &dwMode)) {
            dwMode |= ENABLE_VIRTUAL_TERMINAL_PROCESSING;
            SetConsoleMode(hOut, dwMode);
        }
    }
#endif
}

// PL CONCEPT: Functions / Procedures - Subroutine to clear the console output screen.
void clearScreen() {
#ifdef _WIN32
    std::system("cls");
#else
    std::system("clear");
#endif
}

// PL CONCEPT: Functions / Procedures - Subroutine to pause execution until enter is pressed.
void waitForEnter() {
    std::cout << "\nPress Enter to continue...";
    std::string dummy;
    std::getline(std::cin, dummy);
}

// PL CONCEPT: Functions / Procedures - Main orchestrator function serving as program entry point.
int main() {
    enableVTMode();

    std::srand(static_cast<unsigned int>(std::time(nullptr)));

    // PL CONCEPT: Scope and Environment - Local variable engine is allocated on the stack (automatic lifetime).
    // PL CONCEPT: Scope and Environment - Destructor cascade triggers when engine goes out of scope on main exit.
    GameEngine engine;
    bool running = true;

    while (running) {
        if (engine.checkDefeatCondition()) {
            clearScreen();
            std::cout << ANSI_RED << "=================================================\n";
            std::cout << "                   GAME OVER                     \n";
            std::cout << "=================================================\n" << ANSI_RESET;
            std::cout << ANSI_RED << "\n  DEFEAT: Your resource gather limits are depleted,\n";
            std::cout << "  you lack the resources to train new soldiers,\n";
            std::cout << "  and your active military power (" << engine.getTotalArmyPower() << ") is insufficient\n";
            std::cout << "  to defeat the weakest remaining enemy outpost (" << engine.getWeakestRemainingOutpostPower() << ").\n\n";
            std::cout << "  Your kingdom has fallen into complete stagnation!\n" << ANSI_RESET;
            std::cout << ANSI_RED << "=================================================\n\n" << ANSI_RESET;
            waitForEnter();
            running = false;
            break;
        }

        clearScreen();

        std::cout << ANSI_CYAN << "=================================================\n";
        std::cout << "             EVEREARN STRATEGY GAME              \n";
        std::cout << "=================================================\n" << ANSI_RESET;

        engine.drawMap();

        Resources res = engine.getResources();
        std::cout << "\n  Resources -> Gold: " << ANSI_GREEN << res.gold << ANSI_RESET 
                  << " | Wood: " << ANSI_GREEN << res.wood << ANSI_RESET
                  << " | Total Army Power: " << ANSI_MAGENTA << engine.getTotalArmyPower() << ANSI_RESET << "\n";
        std::cout << "  Army Stats -> Size: " << ANSI_CYAN << engine.getArmySize() << ANSI_RESET 
                  << " | Gathers Left: " << ANSI_YELLOW << engine.getGatherLimitRemaining() << "/3" << ANSI_RESET << "\n";

        std::cout << ANSI_YELLOW << "\n--- ACTIONS ---" << ANSI_RESET << "\n";
        std::cout << "1. Gather Resources (Adds random Gold & Wood)\n";
        std::cout << "2. Train/Recycle Units (Warrior: 50G | Archer: 30G + 20W)\n";
        std::cout << "3. View Army (Invokes actions polymorphically)\n";
        std::cout << "4. Battle Enemy Outposts (Target outpost 1, 2, or 3)\n";
        std::cout << "5. Exit Game (Frees all allocated heap memory)\n";
        std::cout << "Enter your choice (1-5): ";

        // PL CONCEPT: Exception Handling - try block encapsulates interactive choices to catch errors gracefully.
        try {
            // PL CONCEPT: Scope and Environment - Local stack variable choice with automatic scope.
            int choice;
            if (!(std::cin >> choice)) {
                std::cin.clear();
                std::cin.ignore(10000, '\n');
                // PL CONCEPT: Exception Handling - Throwing custom exception when input is non-numeric.
                throw InvalidInputException("Input must be a valid integer choice.");
            }
            std::cin.ignore(10000, '\n');

            switch (choice) {
                case 1:
                    engine.gatherResources();
                    waitForEnter();
                    break;
                case 2: {
                    // PL CONCEPT: Scope and Environment - Localized Block Scope for case 2.
                    bool inHub = true;
                    while (inHub) {
                        std::cout << ANSI_YELLOW << "\n--- MILITARY HUB ---" << ANSI_RESET << "\n";
                        std::cout << "1. Train Warrior (50 Gold, 0 Wood)\n";
                        std::cout << "2. Train Archer  (30 Gold, 20 Wood)\n";
                        std::cout << "3. Recycle / Dismiss a Unit (Refunds 50% cost)\n";
                        std::cout << "4. Go Back to Main Menu\n";
                        std::cout << "Select Choice (1-4): ";

                        int hubChoice;
                        if (!(std::cin >> hubChoice)) {
                            std::cin.clear();
                            std::cin.ignore(10000, '\n');
                            throw InvalidInputException("Input must be a valid integer choice.");
                        }
                        std::cin.ignore(10000, '\n');

                        if (hubChoice == 1 || hubChoice == 2) {
                            std::cout << "Enter unit name (or press Enter for default): ";
                            std::string customName;
                            std::getline(std::cin, customName);
                            engine.trainUnit(hubChoice, customName);
                            waitForEnter();
                        } else if (hubChoice == 3) {
                            // PL CONCEPT: Scope and Environment - Localized Block Scope for sub-menu.
                            bool inDismiss = true;
                            while (inDismiss) {
                                std::cout << ANSI_YELLOW << "\n--- RECYCLE / DISMISS UNIT ---" << ANSI_RESET << "\n";
                                std::cout << "1. Dismiss Warrior (Refunds: 25 Gold)\n";
                                std::cout << "2. Dismiss Archer  (Refunds: 15 Gold, 10 Wood)\n";
                                std::cout << "3. Cancel / Go Back\n";
                                std::cout << "Select Unit Type (1-3): ";

                                int dismissChoice;
                                if (!(std::cin >> dismissChoice)) {
                                    std::cin.clear();
                                    std::cin.ignore(10000, '\n');
                                    throw InvalidInputException("Input must be a valid integer choice.");
                                }
                                std::cin.ignore(10000, '\n');

                                if (dismissChoice == 1 || dismissChoice == 2) {
                                    engine.dismissUnit(dismissChoice);
                                    waitForEnter();
                                    inDismiss = false;
                                } else if (dismissChoice == 3) {
                                    inDismiss = false;
                                } else {
                                    throw InvalidInputException("Invalid Choice! Please select 1, 2, or 3.");
                                }
                            }
                        } else if (hubChoice == 4) {
                            inHub = false;
                        } else {
                            throw InvalidInputException("Invalid Choice! Please select 1, 2, 3, or 4.");
                        }
                    }
                    break;
                }
                case 3:
                    engine.viewArmy();
                    waitForEnter();
                    break;
                case 4: {
                    // PL CONCEPT: Scope and Environment - Localized Block Scope for case 4.
                    std::cout << ANSI_YELLOW << "\nChoose an Outpost to Attack:\n" << ANSI_RESET;
                    std::cout << "1. Outpost 1 (Power: " << engine.getOutpostPower(1) << ") - "
                              << (engine.isOutpostConquered(1) ? (std::string(ANSI_GREEN) + "[CONQUERED]" + ANSI_RESET) : (std::string(ANSI_RED) + "[ACTIVE]" + ANSI_RESET)) << "\n";
                    std::cout << "2. Outpost 2 (Power: " << engine.getOutpostPower(2) << ") - "
                              << (engine.isOutpostConquered(2) ? (std::string(ANSI_GREEN) + "[CONQUERED]" + ANSI_RESET) : (std::string(ANSI_RED) + "[ACTIVE]" + ANSI_RESET)) << "\n";
                    std::cout << "3. Outpost 3 (Power: " << engine.getOutpostPower(3) << ") - "
                              << (engine.isOutpostConquered(3) ? (std::string(ANSI_GREEN) + "[CONQUERED]" + ANSI_RESET) : (std::string(ANSI_RED) + "[ACTIVE]" + ANSI_RESET)) << "\n";
                    std::cout << "4. Cancel / Back to Main Menu\n";
                    std::cout << "Select outpost (1-4): ";

                    int outpostChoice;
                    if (!(std::cin >> outpostChoice)) {
                        std::cin.clear();
                        std::cin.ignore(10000, '\n');
                        throw InvalidInputException("Input must be a valid integer choice.");
                    }
                    std::cin.ignore(10000, '\n');

                    if (outpostChoice == 4) {
                        break;
                    } else if (outpostChoice >= 1 && outpostChoice <= 3) {
                        engine.battleOutpost(outpostChoice);

                        if (engine.allOutpostsConquered()) {
                            clearScreen();
                            std::cout << ANSI_CYAN << "=================================================\n";
                            std::cout << "               GRAND VICTORY!                    \n";
                            std::cout << "=================================================\n" << ANSI_RESET;
                            std::cout << ANSI_GREEN << "\n  Congratulations! You have conquered all three enemy\n";
                            std::cout << "  outposts and secured the realm of Everearn!\n\n";
                            std::cout << "  The bards will sing of your triumph for ages.\n" << ANSI_RESET;
                            std::cout << ANSI_CYAN << "=================================================\n\n" << ANSI_RESET;
                            waitForEnter();
                            running = false;
                        } else {
                            waitForEnter();
                        }
                    } else {
                        throw InvalidInputException("Invalid Choice! Please select 1, 2, 3, or 4.");
                    }
                    break;
                }
                case 5:
                    std::cout << "\nCleaning up memory and exiting... Goodbye!\n";
                    waitForEnter();
                    running = false;
                    break;
                default:
                    throw InvalidInputException("Invalid menu option! Please select a number between 1 and 5.");
            }
        }
        // PL CONCEPT: Exception Handling - catch blocks to handle runtime issues without crashing the program.
        catch (const InsufficientResourcesException& e) {
            std::cout << ANSI_RED << "\n>>> [RESOURCE ERROR] " << e.what() << ANSI_RESET << "\n";
            waitForEnter();
        }
        catch (const InvalidInputException& e) {
            std::cout << ANSI_RED << "\n>>> [INPUT ERROR] " << e.what() << ANSI_RESET << "\n";
            waitForEnter();
        }
        catch (const std::exception& e) {
            std::cout << ANSI_RED << "\n>>> [SYSTEM ERROR] " << e.what() << ANSI_RESET << "\n";
            waitForEnter();
        }
    }

    return 0;
}
