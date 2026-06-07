#ifndef EXCEPTIONS_H
#define EXCEPTIONS_H

#include <exception>
#include <string>

// PL CONCEPT: User-defined Types - Custom exception classes are defined as classes.
// PL CONCEPT: Exception Handling - Custom exception classes inherit from the standard std::exception base class.
class InsufficientResourcesException : public std::exception {
private:
    // PL CONCEPT: Abstraction & Encapsulation - Private member variables restrict direct access to keep data safe.
    std::string message;

public:
    // PL CONCEPT: Scope and Environment - Constant reference passing prevents copy overhead on the call stack.
    explicit InsufficientResourcesException(const std::string& msg) : message(msg) {}

    // PL CONCEPT: Polymorphism - Overriding the virtual what() method to support runtime dynamic dispatch.
    virtual const char* what() const noexcept override {
        return message.c_str();
    }
};

// PL CONCEPT: User-defined Types - Declaring a custom class for input validation errors.
class InvalidInputException : public std::exception {
private:
    // PL CONCEPT: Abstraction & Encapsulation - Private access control boundary protects the exception message.
    std::string message;

public:
    // PL CONCEPT: Scope and Environment - Parameter msg is passed by constant reference to avoid unnecessary stack allocation.
    explicit InvalidInputException(const std::string& msg) : message(msg) {}

    // PL CONCEPT: Polymorphism - Overriding virtual what() allows polymorphic error messaging.
    virtual const char* what() const noexcept override {
        return message.c_str();
    }
};

#endif // EXCEPTIONS_H
