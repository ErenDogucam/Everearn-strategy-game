#include "Archer.h"
#include <iostream>

// PL CONCEPT: Functions / Procedures - Constructor implementation for derived class Archer.
// PL CONCEPT: Scope and Environment - Initializing the base Unit class using parameters with automatic stack lifetime.
// PL CONCEPT: Scope and Environment - Constant reference passing of the name parameter string.
Archer::Archer(const std::string& name)
    : Unit(name, UnitType::Archer, 10, 30, 20) {}

// PL CONCEPT: Polymorphism - Implementation of overridden performAction method for dynamic dispatch.
void Archer::performAction() {
    std::cout << "[Archer] " << getName() << " shoots a flaming arrow! (Power: " << getPower() << ")\n";
}
