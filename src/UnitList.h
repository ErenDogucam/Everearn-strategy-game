#ifndef UNITLIST_H
#define UNITLIST_H

#include "Unit.h"

// PL CONCEPT: User-defined Types - Struct is used to represent nodes of the linked list.
// PL CONCEPT: Dynamic Data Structures - Defining a custom node structure containing unit pointers.
struct UnitNode {
    // PL CONCEPT: Dynamic Memory / Heap Usage - Storing a pointer to a dynamically allocated Unit object.
    Unit* unit;
    UnitNode* next;

    UnitNode(Unit* u);
};

// PL CONCEPT: User-defined Types - Class declaration for custom linked list UnitList.
// PL CONCEPT: Abstraction & Encapsulation - UnitList encapsulates pointer-based linked list structures.
class UnitList {
private:
    // PL CONCEPT: Scope and Environment - Instance variables defined with object lifetime.
    UnitNode* head;
    int size;

public:
    UnitList();
    
    // PL CONCEPT: Dynamic Memory / Heap Usage - Destructor automatically releases heap-allocated nodes.
    ~UnitList();

    // PL CONCEPT: Functions / Procedures - Operations to traverse, output, or modify list elements.
    void append(Unit* unit);
    int getSize() const;
    int getTotalPower() const;
    void printAll() const;
    
    // PL CONCEPT: Dynamic Memory / Heap Usage - Explicit clear method to purge all allocations.
    void clear();

    // PL CONCEPT: Dynamic Data Structures - Method to unhook and delete a random node.
    // PL CONCEPT: Dynamic Memory / Heap Usage - Explicitly deallocates memory of the removed unit.
    bool removeRandomUnit();

    // PL CONCEPT: Dynamic Data Structures - Method to search, unlink, and delete a node by its type.
    // PL CONCEPT: Scope and Environment - Constant reference passing of type string.
    // PL CONCEPT: Dynamic Memory / Heap Usage - Explicitly deallocates memory of the dismissed unit.
    bool removeUnitByType(const std::string& type);
};

#endif // UNITLIST_H
