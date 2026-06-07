#ifndef RESOURCES_H
#define RESOURCES_H

// PL CONCEPT: User-defined Types - Struct represents a custom data bundle representing Gold and Wood resources.
struct Resources {
    // PL CONCEPT: Scope and Environment - Instance variables representing the properties of a Resources object.
    int gold;
    int wood;

    // PL CONCEPT: Functions / Procedures - Constructor declared with default parameters.
    Resources(int g = 0, int w = 0);

    // PL CONCEPT: Operator Overloading - Custom operator+ overloaded for the Resources structure.
    // PL CONCEPT: Scope and Environment - Constant reference passing of the other parameter for call stack optimization.
    Resources operator+(const Resources& other) const;

    // PL CONCEPT: Operator Overloading - Custom operator- overloaded for subtraction of resource values.
    // PL CONCEPT: Scope and Environment - Constant reference passing of the other parameter for call stack optimization.
    Resources operator-(const Resources& other) const;
};

#endif // RESOURCES_H
