#ifndef GAMEENGINE_H
#define GAMEENGINE_H

#include "Resources.h"
#include "UnitList.h"
#include <string>

// PL CONCEPT: User-defined Types - Class declaration for GameEngine.
// PL CONCEPT: Abstraction & Encapsulation - GameEngine encapsulates resources, army lists, and coordinate logic.
class GameEngine {
private:
    // PL CONCEPT: Scope and Environment - Instance variables representing the properties and state of a GameEngine object.
    Resources playerResources;
    UnitList playerArmy;
    // PL CONCEPT: Type Usage / Type Design - Using static array structures for outposts status and locations.
    bool outpostsConquered[3];
    int gatherLimitRemaining;

    int outpostRow[3];
    int outpostCol[3];
    int outpostPowers[3];
    int outpostGoldRewards[3];
    int outpostWoodRewards[3];

    // PL CONCEPT: Scope and Environment - Class-level variables with static lifetimes persisting across the entire program.
    static int warriorCount;
    static int archerCount;

public:
    GameEngine();

    // PL CONCEPT: Functions / Procedures - Declaring core gameplay processing subroutines.
    void gatherResources();
    // PL CONCEPT: Scope and Environment - Constant reference passing of customName to avoid copying strings.
    void trainUnit(int choice, const std::string& customName);
    void viewArmy() const;
    void battleOutpost(int choice);
    void dismissUnit(int choice);

    void drawMap() const;
    bool isOutpostConquered(int index) const;
    bool allOutpostsConquered() const;

    Resources getResources() const;
    int getArmySize() const;
    int getTotalArmyPower() const;
    int getGatherLimitRemaining() const;

    int getOutpostPower(int index) const;
    int getOutpostGoldReward(int index) const;
    int getOutpostWoodReward(int index) const;

    bool checkDefeatCondition() const;
    int getWeakestRemainingOutpostPower() const;
};

#endif // GAMEENGINE_H
