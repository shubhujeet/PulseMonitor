# M03 – CPU and Memory Utilization

**Project:** Pulse Monitor  
**Milestone:** M03  
**Version:** 0.4.0  
**Language:** C++20  
**Platform:** Windows  
**Status:** Implementation completed; core tests passed

---

## 1. Objective

The objective of M03 is to implement CPU and memory utilization calculations.

In M02, Pulse Monitor retrieved basic system information, including the number of logical processors and physical memory details.

M03 builds upon that foundation by calculating:

- Overall CPU utilization percentage.
- Physical memory utilization percentage.

The milestone also introduces reusable monitoring components and validates their calculations through automated tests.

## 2. Scope

The following functionality is included in M03:

| Feature | Description |
|---|---|
| CPU monitoring interface | Defines the CPU monitoring component |
| CPU time collection | Retrieves cumulative CPU times from Windows |
| CPU utilization calculation | Calculates CPU usage from consecutive readings |
| Memory monitoring interface | Defines the memory calculation component |
| Memory utilization calculation | Calculates used physical memory percentage |
| Optional results | Represents unavailable or invalid readings |
| Core tests | Validates CPU and memory calculations |

## 3. Architecture

M03 introduces two core monitoring components and extends the Windows system collector.

### 3.1 CpuMonitor

**Header:** `include/pulse/core/cpu_monitor.hpp`  
**Implementation:** `src/core/cpu_monitor.cpp`

Purpose:

Calculates overall CPU utilization using consecutive CPU time readings.

The component maintains the previous CPU time snapshot using `std::optional<CpuTimes>`.

Responsibilities:

1. Accept the latest CPU time reading.
2. Store the first reading as the baseline.
3. Compare the current reading with the previous reading.
4. Calculate idle, kernel and user time differences.
5. Calculate CPU utilization percentage.
6. Return `std::nullopt` when a valid calculation cannot be performed.

#### CPU utilization calculation

Windows provides cumulative CPU time information through `GetSystemTimes()`.

The returned values include:

- Idle time
- Kernel time
- User time

Kernel time includes idle time.

Therefore:

`Total CPU Time = Kernel Delta + User Delta`

`Active CPU Time = Total CPU Time - Idle Delta`

The CPU utilization formula is:

`CPU Usage (%) = (Active CPU Time / Total CPU Time) × 100`

Or:

`CPU Usage (%) = ((Total Delta - Idle Delta) / Total Delta) × 100`

#### Why consecutive readings are required

CPU time values are cumulative counters.

A single reading does not tell us how much CPU time was used during a particular interval.

For this reason, CpuMonitor compares two readings:

- Previous reading
- Current reading

The difference between them represents CPU time accumulated during that interval.

The first reading is stored as a baseline, so no utilization percentage is returned until the next reading is available.

#### Invalid CPU readings

The implementation handles invalid situations, including:

- First reading without a previous baseline.
- CPU counters decreasing.
- Zero total CPU time difference.
- Idle time difference exceeding total CPU time difference.

Invalid calculations return `std::nullopt`.

### 3.2 MemoryMonitor

**Header:** `include/pulse/core/memory_monitor.hpp`  
**Implementation:** `src/core/memory_monitor.cpp`

Purpose:

Calculates physical memory utilization from the available and total physical memory values.

Responsibilities:

1. Receive physical memory information.
2. Calculate used physical memory.
3. Calculate memory utilization percentage.
4. Reject invalid memory information.
5. Return the calculated percentage as an optional result.

#### Memory utilization calculation

Windows provides total and available physical memory through `GlobalMemoryStatusEx()`.

The calculation is:

`Used Memory = Total Physical Memory - Available Physical Memory`

The utilization formula is:

`Memory Usage (%) = (Used Memory / Total Physical Memory) × 100`

Example:

| Metric | Value |
|---|---:|
| Total memory | 16,000 MB |
| Available memory | 4,000 MB |
| Used memory | 12,000 MB |
| Memory utilization | 75% |

The implementation rejects invalid input, such as zero total memory or available memory exceeding total memory.

## 4. Windows System Integration

**Header:** `include/pulse/platform/windows/windows_system.hpp`  
**Implementation:** `src/platform/windows/windows_system.cpp`

M03 extends the Windows platform integration to retrieve CPU time information.

The Windows API `GetSystemTimes()` provides:

- Idle time
- Kernel time
- User time

These values are returned as Windows `FILETIME` structures.

### 4.1 FILETIME conversion

A `FILETIME` structure contains two 32-bit values:

- `dwHighDateTime`
- `dwLowDateTime`

These are combined into a 64-bit integer.

The conversion follows:

`Combined Value = (High Value << 32) | Low Value`

The resulting value represents the cumulative CPU time counter.

FILETIME values use 100-nanosecond intervals.

### 4.2 Error handling

The Windows collector checks whether the system API succeeds before returning CPU time information.

If the API call fails, it returns `std::nullopt` instead of providing invalid data.

## 5. Data Structures

M03 uses two important data structures.

### 5.1 CpuTimes

Represents cumulative CPU time information.

It contains:

- `idle_time`
- `kernel_time`
- `user_time`

These values are represented using `std::uint64_t`.

### 5.2 MemoryInfo

Represents physical memory information.

It contains:

- `total_physical_bytes`
- `available_physical_bytes`

These values are represented using `std::uint64_t`.

Both structures separate system information from the calculations performed by the monitoring components.

## 6. Optional Results and Error Handling

M03 uses `std::optional` to represent results that may not be available.

For example:

`std::optional<double>`

This allows the monitoring components to return:

- A valid utilization percentage.
- `std::nullopt` when a valid result cannot be calculated.

This avoids treating invalid readings as actual utilization percentages.

## 7. File Structure Changes

The following files were introduced or extended during M03.

| File | Responsibility |
|---|---|
| `include/pulse/core/cpu_monitor.hpp` | CPU monitoring interface |
| `src/core/cpu_monitor.cpp` | CPU utilization calculation |
| `include/pulse/core/memory_monitor.hpp` | Memory monitoring interface |
| `src/core/memory_monitor.cpp` | Memory utilization calculation |
| `include/pulse/platform/windows/windows_system.hpp` | Windows CPU collection interface |
| `src/platform/windows/windows_system.cpp` | Windows CPU time collection |
| `tests/` | Core calculation tests |
| `CMakeLists.txt` | Build and test configuration |

## 8. Testing and Validation

M03 includes a core test executable named:

`PulseMonitorCoreTests`

The test executable contains four individual test functions.

### 8.1 CPU first reading test

**Function:** `test_cpu_first_reading()`

Purpose:

Verifies that the first CPU reading is stored as the baseline and does not produce a utilization percentage.

Expected result:

`std::nullopt`

### 8.2 CPU utilization calculation test

**Function:** `test_cpu_usage_calculation()`

Test readings:

First reading:

`{100, 200, 100}`

Second reading:

`{125, 250, 150}`

Calculated differences:

| Metric | Difference |
|---|---:|
| Idle delta | 25 |
| Kernel delta | 50 |
| User delta | 50 |
| Total delta | 100 |
| Active delta | 75 |

Expected CPU utilization:

`75%`

The test checks the result using a floating-point tolerance of `0.001`.

### 8.3 Memory utilization calculation test

**Function:** `test_memory_usage_calculation()`

Input:

- Total memory: 16,000 bytes
- Available memory: 4,000 bytes

Expected result:

`75%`

### 8.4 Invalid memory data test

**Function:** `test_invalid_memory_data()`

Input:

- Total memory: 0
- Available memory: 0

Expected result:

`std::nullopt`

This verifies that invalid memory information is rejected.

### 8.5 Test execution

The following commands are used to build and execute the tests.

**Build:**

```bash
cmake --build build
```

**Run tests:**

```bash
ctest --test-dir build --output-on-failure
```

Recorded test output:

```text
Test project D:/Shubhujeet/Projects/C++/PulseMonitor/build

Start 1: PulseMonitorCoreTests
1/1 Test #1: PulseMonitorCoreTests ............ Passed

100% tests passed out of 1

Total Test time: 0.07 sec
```

The `1/1` result represents one registered CTest executable. That executable runs the four individual test functions.

**Test result:** All four core test functions passed.

## 9. Important Design Decisions

1. **Separation of responsibilities:** CpuMonitor handles CPU calculations, MemoryMonitor handles memory calculations, and the Windows platform component retrieves system-level information.

2. **Consecutive CPU readings:** CPU utilization is calculated using differences between cumulative readings.

3. **64-bit CPU counters:** `std::uint64_t` is used to represent the combined FILETIME values.

4. **Optional results:** Invalid or unavailable readings are represented using `std::nullopt`.

5. **Floating-point calculations:** `double` is used for utilization percentages to avoid integer division and preserve fractional results.

6. **Reusable components:** CPU and memory calculations are separated from application execution and can be tested independently.

## 10. M03 Completion Criteria

- [x] CPU monitoring interface implemented.
- [x] Windows CPU time collection implemented.
- [x] FILETIME conversion implemented.
- [x] CPU utilization calculation implemented.
- [x] CPU baseline handling implemented.
- [x] Invalid CPU counter handling implemented.
- [x] Memory monitoring interface implemented.
- [x] Memory utilization calculation implemented.
- [x] Invalid memory data handling implemented.
- [x] Core test executable created.
- [x] Four core test functions passed.
- [x] CTest reported 1/1 registered test passed.

## 11. Milestone Outcome

M03 establishes the core CPU and memory calculation functionality of Pulse Monitor.

The application can now calculate overall CPU utilization using consecutive system time readings and calculate physical memory utilization using total and available memory information.

The monitoring components are independent, reusable and testable.

This milestone provides the calculation foundation required by M04, where these components are integrated into a continuous real-time monitoring workflow.

---

**Next milestone:** M04 – Real-time Data Collection.