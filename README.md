# Pulse Monitor

**Pulse Monitor** is a Windows system-monitoring desktop application built with modern C++20.

The project aims to provide system performance information through a modular and maintainable software architecture.

## Current Features

- Logical processor count detection
- CPU time collection using the Windows API
- CPU utilization calculation
- Total physical memory detection
- Available and used physical memory calculation
- Memory utilization percentage
- Core calculation tests using CTest

## Technology Stack

- C++20
- CMake
- Windows API
- Standard Template Library (STL)
- CTest
- MinGW / GCC

## Project Architecture

The application is organized into three main layers:

- **Application Layer:** Handles application initialization and output.
- **Core Layer:** Contains platform-independent monitoring calculations and data structures.
- **Windows Platform Layer:** Collects system information using Windows APIs.

## Build Requirements

- Windows
- CMake 3.20 or later
- C++20-compatible compiler
- MinGW or MSVC

## Build Instructions

Configure the project:

```powershell
cmake -S . -B build -G "MinGW Makefiles"
```

Build:

```powershell
cmake --build build
```

Run:

```powershell
.\build\PulseMonitor.exe
```

## Run Tests

```powershell
ctest --test-dir build --output-on-failure
```

## Development Status

**Current Version:** 0.4.0

**Completed Milestones:**
- M00 — Project Foundation
- M01 — Application Architecture
- M02 — Windows System Information
- M03 — CPU and Memory Monitoring

**Planned Development:**
- M04 — Real-time Data Collection
- M05 — Process Monitoring
- M06 — Multithreading
- M07 — Desktop Dashboard
- M08 — Disk and Network Monitoring
- M09 — Testing and Optimization
- M10 — Professional Release

---

This project is being developed as a practical software-engineering learning project with an emphasis on modular architecture, modern C++, and Windows system programming.