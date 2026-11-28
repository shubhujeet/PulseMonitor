# Pulse Monitor — Initial Architecture

**Document ID:** M00  
**Version:** 1.0  
**Project Language:** C++20  
**Status:** Initial Setup

## 1. Project Overview

Pulse Monitor is a desktop system-monitoring application intended to monitor system resources such as CPU, RAM, storage, processes, and other hardware metrics.

The objective is to build a modern, lightweight, and user-friendly desktop application while learning professional C++ software development practices.

## 2. Technology Stack

| Technology | Purpose |
|---|---|
| C++20 | Core application development |
| CMake | Build system configuration |
| MinGW (MSYS2 UCRT64) | C++ compiler and build tools |
| Qt 6 / QML | Planned modern desktop UI |
| VS Code | Development environment |
| Git | Version control (planned) |

## 3. Initial Project Structure

- `src/` — Contains application source code.
- `include/` — Contains header files and declarations.
- `docs/` — Stores project documentation.
- `build/` — Contains generated build files and compiled outputs.
- `CMakeLists.txt` — Defines project configuration and build instructions.

## 4. Initial Application Architecture

### main.cpp
- Entry point of the application.
- Contains the `main()` function.
- Creates the Application object and calls its run function.

### application.hpp
- Declares the Application class.
- Defines the public interface of the application.

### application.cpp
- Implements the Application class.
- Contains application initialization and execution logic.

## 5. Namespace Convention

The project uses `pulse::` as its root namespace.

Initial namespace:

- `pulse::app` — Application initialization and lifecycle.

Future namespaces may include:
- `pulse::ui` — User interface.
- `pulse::system` — System monitoring.
- `pulse::storage` — Data storage.

## 6. Build Workflow

Configure the project:

`cmake -S . -B build -G "MinGW Makefiles"`

Compile the project:

`cmake --build build`

The C++ language standard is configured to C++20 through CMake.

## 7. Initial Architectural Decisions

1. Use C++20 for core application development.
2. Separate declarations (.hpp) from implementations (.cpp).
3. Keep the main entry point separate from application logic.
4. Use namespaces to organize application modules.
5. Use CMake to manage project configuration and compilation.
6. Plan Qt 6/QML for the modern desktop interface.

## 8. Future Architecture

The application is expected to evolve into separate modules for:

- System monitoring.
- Resource collection.
- Data processing.
- User interface.
- Configuration and storage.

These modules will be introduced incrementally as the project develops.

---

**Document Status:** Initial baseline — M00  
**Last Updated:** November 2026