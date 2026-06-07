#ifndef WARRIOR_H
#define WARRIOR_H

#include "Unit.h"

// PL CONCEPT: User-defined Types - Class declaration for derived subclass Warrior.
// PL CONCEPT: Polymorphism - Subclass Warrior inherits from abstract base class Unit.
class Warrior : public Unit {
public:
    // PL CONCEPT: Scope and Environment - Constant reference passing of the name parameter string.
    explicit Warrior(const std::string& name);

    // PL CONCEPT: Polymorphism - Overriding the performAction method to implement subclass behavior.
    virtual void performAction() override;
};

#endif // WARRIOR_H
