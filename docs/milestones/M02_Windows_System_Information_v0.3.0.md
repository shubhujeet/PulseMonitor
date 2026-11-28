# M02 – Windows System Information

**Project:** Pulse Monitor  
**Milestone:** M02  
**Version:** 0.3.0  
**Technology:** C++20, Windows API  
**Status:** Completed

---

## 1. Objective

The objective of M02 was to implement the initial system information retrieval functionality using the Windows API.

The application retrieves basic CPU and physical memory information and displays it through the application layer.

## 2. Features Implemented

- Logical processor count retrieval.
- Total physical RAM retrieval.
- Available physical RAM retrieval.
- Used physical RAM calculation.
- RAM conversion from bytes to GiB.
- Basic API failure handling.

## 3. Windows APIs Used

| Windows API | Purpose |
|---|---|
| `GetSystemInfo()` | Retrieves system information, including logical processor count. |
| `GlobalMemoryStatusEx()` | Retrieves physical and virtual memory information. |

### Important Windows structures

**SYSTEM_INFO**
- `dwNumberOfProcessors`: Number of logical processors.

**MEMORYSTATUSEX**
- `dwLength`: Size of the structure.
- `ullTotalPhys`: Total physical RAM in bytes.
- `ullAvailPhys`: Available physical RAM in bytes.

## 4. Code Architecture

### Files modified

| File | Responsibility |
|---|---|
| `system_info.hpp` | Declares SystemInfo and MemoryInfo. |
| `system_info.cpp` | Implements Windows system information retrieval. |
| `application.cpp` | Calls system information functions and displays results. |

### Namespace

`pulse::core`

The SystemInfo class encapsulates system information retrieval and keeps Windows-specific implementation separate from the application layer.

## 5. Technical Decisions

### 5.1 Fixed-width integer types

Used `std::uint32_t` for logical processor count and `std::uint64_t` for physical memory values.

### 5.2 MemoryInfo structure

Introduced a `MemoryInfo` structure to group related memory information:

- Total physical memory.
- Available physical memory.

### 5.3 std::optional

Used `std::optional<MemoryInfo>` to represent the possibility that memory information retrieval may fail.

- Returns a valid MemoryInfo object when successful.
- Returns `std::nullopt` when the Windows API call fails.

### 5.4 Memory unit conversion

Windows provides physical memory values in bytes.

The application converts bytes into GiB for readable display.

Conversion formula:

`GiB = Bytes / (1024 × 1024 × 1024)`

### 5.5 Error handling

Checked the return value of `GlobalMemoryStatusEx()` before accessing the returned memory information.

## 6. C++ Concepts Learned

- Windows API integration.
- Structures and member access.
- Static member functions.
- Fixed-width integer types.
- Pointers and the address-of operator.
- `sizeof` operator.
- `constexpr` constants.
- `std::optional` and `std::nullopt`.
- Early return and guard clauses.
- Returning structures from functions.
- Separating declarations and implementations.

## 7. Implementation Results

| Information | Result |
|---|---|
| Logical processors | 16 |
| Total physical RAM | Retrieved successfully |
| Available physical RAM | Retrieved successfully |
| Used physical RAM | Calculated |
| Memory display | GiB |

## 8. Challenges and Learning

**Challenge 1: Understanding Windows API structures**

Learned how Windows API functions populate structures through pointers.

**Challenge 2: Understanding API failure handling**

Learned that Windows API functions can report success or failure and that their return values are different from the information they populate.

**Challenge 3: Handling potentially unavailable results**

Learned how `std::optional` communicates whether a valid result exists.

**Challenge 4: Memory unit conversion**

Learned the difference between bytes and binary memory units such as KiB, MiB and GiB.

## 9. Milestone Outcome

Successfully implemented the initial Windows system information layer.

The application can now retrieve logical processor count and physical memory information through the Windows API.

This establishes the foundation for future system monitoring functionality.

## 10. Next Milestone

**M03 – CPU and Memory Utilization**

Planned focus:
- CPU utilization measurement.
- Memory utilization percentage.
- Collecting and comparing system measurements over time.
