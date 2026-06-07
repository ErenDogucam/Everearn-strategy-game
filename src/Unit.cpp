#include "Unit.h"

// PL CONCEPT: Functions / Procedures - Constructor implementation for the Unit base class.
// PL CONCEPT: Scope and Environment - Initializing instance variables via constructor initialization lists from local parameters.
// PL CONCEPT: Scope and Environment - Constant reference passing of the name parameter string.
Unit::Unit(const std::string& name, UnitType type, int power, int gold, int wood)
    : name(name), type(type), power(power), costGold(gold), costWood(wood) {}

// PL CONCEPT: Abstraction & Encapsulation - Accessor methods provide safe access to encapsulated data.
std::string Unit::getName() const {
    return name;
}

UnitType Unit::getType() const {
    return type;
}

int Unit::getPower() const {
    return power;
}

int Unit::getCostGold() const {
    return costGold;
}

int Unit::getCostWood() const {
    return costWood;
}
