#ifndef UNIT_H
#define UNIT_H

#include <string>

// PL CONCEPT: Type Usage / Type Design - Strongly typed enum class defines Warrior and Archer types safely.
enum class UnitType {
    Warrior,
    Archer
};

// PL CONCEPT: User-defined Types - Class declaration defines the custom abstract class Unit.
// PL CONCEPT: Abstraction & Encapsulation - Unit forms an abstract class hiding internal states with public methods.
class Unit {
private:
    // PL CONCEPT: Scope and Environment - Instance variables defined with object lifetime.
    std::string name;
    UnitType type;
    int power;
    int costGold;
    int costWood;

public:
    // PL CONCEPT: Scope and Environment - Constant reference passing used for name string parameter.
    Unit(const std::string& name, UnitType type, int power, int gold, int wood);

    // PL CONCEPT: Polymorphism - Declaring a virtual destructor to ensure proper cleanup of subclass instances.
    virtual ~Unit() = default;

    // PL CONCEPT: Polymorphism - Pure virtual function performAction makes the class abstract.
    virtual void performAction() = 0;

    // PL CONCEPT: Abstraction & Encapsulation - Public getter methods expose property values without letting external code modify them.
    std::string getName() const;
    UnitType getType() const;
    int getPower() const;
    int getCostGold() const;
    int getCostWood() const;
};

#endif // UNIT_H
