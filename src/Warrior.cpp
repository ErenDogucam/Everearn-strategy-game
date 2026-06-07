#include "Warrior.h"
#include <iostream>

// PL CONCEPT: Functions / Procedures - Constructor implementation for derived class Warrior.
// PL CONCEPT: Scope and Environment - Initializing the base Unit class using parameters with automatic stack lifetime.
// PL CONCEPT: Scope and Environment - Constant reference passing of the name parameter string.
Warrior::Warrior(const std::string& name)
    : Unit(name, UnitType::Warrior, 15, 50, 0) {}

// PL CONCEPT: Polymorphism - Implementation of overridden performAction method for dynamic dispatch.
void Warrior::performAction() {
    std::cout << "[Warrior] " << getName() << " swings a mighty broadsword! (Power: " << getPower() << ")\n";
}
