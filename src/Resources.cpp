#include "Resources.h"

// PL CONCEPT: Functions / Procedures - Constructor implementation to initialize resources.
// PL CONCEPT: Scope and Environment - Local variables g and w are used to initialize instance variables.
Resources::Resources(int g, int w) : gold(g), wood(w) {}

// PL CONCEPT: Operator Overloading - Implementation of operator+ for the Resources struct.
// PL CONCEPT: Scope and Environment - Local parameter other is passed by constant reference to optimize stack space.
Resources Resources::operator+(const Resources& other) const {
    return Resources(this->gold + other.gold, this->wood + other.wood);
}

// PL CONCEPT: Operator Overloading - Implementation of operator- for the Resources struct.
// PL CONCEPT: Scope and Environment - Local parameter other is passed by constant reference to optimize stack space.
Resources Resources::operator-(const Resources& other) const {
    return Resources(this->gold - other.gold, this->wood - other.wood);
}
