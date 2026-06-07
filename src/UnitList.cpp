#include "UnitList.h"
#include <iostream>
#include <cstdlib>
#include "Warrior.h"
#include "Archer.h"

// PL CONCEPT: Functions / Procedures - Constructor for helper node.
UnitNode::UnitNode(Unit* u) : unit(u), next(nullptr) {}

// PL CONCEPT: Functions / Procedures - Constructor for Singly Linked List class.
UnitList::UnitList() : head(nullptr), size(0) {}

// PL CONCEPT: Dynamic Memory / Heap Usage - Destructor calls clear to release all allocated memory.
UnitList::~UnitList() {
    clear();
}

// PL CONCEPT: Dynamic Data Structures - Appending a node requires pointer traversal to locate the tail and rewiring its next pointer.
void UnitList::append(Unit* unit) {
    // PL CONCEPT: Dynamic Memory / Heap Usage - Allocating a new UnitNode on the heap using new.
    // PL CONCEPT: Scope and Environment - Local stack variables newNode and current are automatic variables scoped to this method.
    UnitNode* newNode = new UnitNode(unit);
    
    if (head == nullptr) {
        head = newNode;
    } else {
        UnitNode* current = head;
        while (current->next != nullptr) {
            current = current->next;
        }
        current->next = newNode;
    }
    size++;
}

int UnitList::getSize() const {
    return size;
}

// PL CONCEPT: Dynamic Data Structures - Traverses the pointer links to sum total powers.
int UnitList::getTotalPower() const {
    // PL CONCEPT: Scope and Environment - Local automatic variables total and current exist only within the method stack frame.
    int total = 0;
    UnitNode* current = head;
    while (current != nullptr) {
        total += current->unit->getPower();
        current = current->next;
    }
    return total;
}

// PL CONCEPT: Dynamic Data Structures - Traverse through list nodes using next pointers.
void UnitList::printAll() const {
    if (head == nullptr) {
        std::cout << "   (No active units in your army)\n";
        return;
    }
    // PL CONCEPT: Scope and Environment - Local pointer current scopes to the stack.
    UnitNode* current = head;
    int index = 1;
    while (current != nullptr) {
        std::cout << "   " << index++ << ". ";
        // PL CONCEPT: Polymorphism - Indirect virtual call to performAction via the base class Unit pointer resolves at runtime.
        current->unit->performAction();
        current = current->next;
    }
}

// PL CONCEPT: Dynamic Memory / Heap Usage - Releasing all dynamic Node and Unit memory.
// PL CONCEPT: Dynamic Data Structures - Loop traversing and dismantling all node relations.
void UnitList::clear() {
    // PL CONCEPT: Scope and Environment - Local pointers current and nextNode are stack automatic.
    UnitNode* current = head;
    while (current != nullptr) {
        UnitNode* nextNode = current->next;
        
        // PL CONCEPT: Dynamic Memory / Heap Usage - Deallocating the dynamic Unit instance using delete.
        delete current->unit;
        // PL CONCEPT: Dynamic Memory / Heap Usage - Deallocating the dynamic UnitNode instance using delete.
        delete current;
        
        current = nextNode;
    }
    head = nullptr;
    size = 0;
}

// PL CONCEPT: Dynamic Data Structures - Deleting a node in-place requires patch-wiring the previous node's next pointer.
// PL CONCEPT: Dynamic Memory / Heap Usage - Manually reclaiming heap space of the target casualty and its node container.
bool UnitList::removeRandomUnit() {
    if (size == 0 || head == nullptr) {
        return false;
    }

    // PL CONCEPT: Scope and Environment - Scoping index, prev, and current as automatic variables of this procedure.
    int index = std::rand() % size;
    UnitNode* prev = nullptr;
    UnitNode* current = head;

    for (int i = 0; i < index; ++i) {
        prev = current;
        current = current->next;
    }

    // PL CONCEPT: Dynamic Data Structures - Rewiring pointers to bypass the selected casualty node.
    if (prev == nullptr) {
        head = current->next;
    } else {
        prev->next = current->next;
    }

    std::cout << "   [Casualty] Unit '" << current->unit->getName() << "' was lost in battle!\n";

    // PL CONCEPT: Dynamic Memory / Heap Usage - Reclaiming memory of Unit object.
    delete current->unit;
    // PL CONCEPT: Dynamic Memory / Heap Usage - Reclaiming memory of Node wrapper.
    delete current;

    size--;
    return true;
}

// PL CONCEPT: Dynamic Data Structures - Traverses the Singly-Linked structure to locate type matches, unlinking if found.
// PL CONCEPT: Scope and Environment - Constant reference passing of type string.
bool UnitList::removeUnitByType(const std::string& type) {
    if (size == 0 || head == nullptr) {
        return false;
    }

    // PL CONCEPT: Scope and Environment - Local automatic stack parameters for traversing.
    UnitNode* prev = nullptr;
    UnitNode* current = head;

    while (current != nullptr) {
        bool typeMatched = false;

        // PL CONCEPT: Polymorphism / RTTI (Run-Time Type Information)
        // dynamic_cast converts the base class pointer (Unit*) to a derived subclass pointer at runtime.
        // If the dynamic object on the heap does not match the target subclass, it safely returns nullptr.
        if (type == "Warrior") {
            if (dynamic_cast<Warrior*>(current->unit) != nullptr) {
                typeMatched = true;
            }
        } else if (type == "Archer") {
            if (dynamic_cast<Archer*>(current->unit) != nullptr) {
                typeMatched = true;
            }
        } else {
            return false; // Invalid type parameter passed to the procedure.
        }

        if (typeMatched) {
            // PL CONCEPT: Dynamic Data Structures - Rewiring adjacent pointers to excise the found node from the chain.
            if (prev == nullptr) {
                head = current->next;
            } else {
                prev->next = current->next;
            }

            // PL CONCEPT: Dynamic Memory / Heap Usage - Frees heap allocations of the unlinked node.
            // Explicitly deallocating both the concrete Unit instance and its structural Node wrapper.
            delete current->unit;
            delete current;

            size--;
            return true;
        }
        prev = current;
        current = current->next;
    }

    return false;
}
