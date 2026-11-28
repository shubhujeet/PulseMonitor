# Pulse Monitor — M01: Application Architecture

**Milestone:** M01  
**Version:** 0.2.0  
**Status:** Completed  
**Language:** C++20

## 1. Objective

Establish the core application architecture using C++20.

The goal is to create a structured application foundation with a separate entry point, application class, and organized source and header files.

## 2. Application Structure

Document the responsibilities of the following files:

- `main.cpp` — Application entry point; contains the main() function.
- `application.hpp` — Declares the Application class and its public interface.
- `application.cpp` — Implements the Application class and its functionality.

## 3. C++ Concepts Implemented

- Classes and Objects
- Constructors and Destructors
- Public and Private Access Specifiers
- Function Declaration and Definition
- Header Files and Source Files
- Namespaces
- Header Guards (`#pragma once`)
- Function Calls across Multiple Source Files

## 4. Application Lifecycle

Document the execution flow:

1. Program execution starts in main().
2. An Application object is created.
3. The constructor initializes the application.
4. The run() function executes the application logic.
5. The application finishes execution.
6. The destructor handles cleanup when the object is destroyed.

## 5. Namespace Convention

The application uses:

`pulse::app`

Purpose: Organize application-related classes and prevent naming conflicts.

## 6. Build Configuration

- Language standard: C++20
- Build system: CMake
- Compiler: MinGW (MSYS2 UCRT64)
- Build generator: MinGW Makefiles

Configuration:

`cmake -S . -B build -G "MinGW Makefiles"`

Compilation:

`cmake --build build`

## 7. Implementation Results

Document the following:

- Application class successfully created.
- Constructor and destructor implemented.
- Public and private members established.
- Application initialization and shutdown logic implemented.
- Application successfully compiled.
- Application successfully executed.

## 8. Challenges and Learnings

Record important concepts learned during implementation:

- Difference between declaration and definition.
- How the compiler and linker connect multiple source files.
- How namespaces organize code.
- How CMake manages the build process.
- How an application lifecycle works.

## 9. Next Milestone

**M02 — Windows System Information**

Objective: Begin collecting basic Windows system information for Pulse Monitor.

Planned version: v0.3.0

---

**Milestone:** M01  
**Version:** 0.2.0  
**Status:** Completed