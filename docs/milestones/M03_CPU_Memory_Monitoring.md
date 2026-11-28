# M03 — CPU and Memory Monitoring

**Version:** 0.4.0
**Status:** Implementation and core tests completed

## 1. Objective

Implement CPU and physical memory monitoring capabilities using modern C++20 and the Windows API.

## 2. Features Implemented

- Logical processor count detection
- CPU time collection using Windows `GetSystemTimes()`
- FILETIME-to-uint64 conversion
- CPU utilization calculation using consecutive readings
- Total physical memory detection
- Available and used physical memory calculation
- Memory utilization percentage
- Invalid input handling through `std::optional`

## 3. Architecture

### Core Layer
Contains platform-independent data structures and monitoring calculations.

### Windows Platform Layer
Collects raw CPU time counters using the Windows API and converts them into standard C++ data types.

### Application Layer
Integrates monitoring components and displays system information.

## 4. Important Implementation Concepts

- CPU utilization requires two consecutive readings.
- The first reading establishes a baseline.
- Kernel time includes idle time.
- CPU utilization is calculated from total and idle time differences.
- Memory utilization is calculated using used and total physical memory.
- Invalid readings are handled safely.

## 5. Testing

Core tests were executed using CTest.

Validated checks:
- CPU first reading
- CPU utilization calculation
- Memory utilization calculation
- Invalid memory data

**Result:** 1/1 CTest test executable passed, containing four successful checks.

## 6. Technologies

- C++20
- CMake
- Windows API
- STL
- CTest
- MinGW/GCC

## 7. Future Improvements

- Continuous real-time monitoring
- Process monitoring
- Multithreaded data collection
- Desktop dashboard
- Disk and network monitoring

## 8. Milestone Outcome

M03 establishes the CPU and memory monitoring foundation for Pulse Monitor, with separate collection and calculation responsibilities.