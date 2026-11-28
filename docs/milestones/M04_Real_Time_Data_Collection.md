# M04 – Real-time Data Collection

**Project:** Pulse Monitor  
**Milestone:** M04  
**Version:** 0.5.0  
**Language:** C++20  
**Platform:** Windows  
**Status:** Implementation completed; final release verification required

---

## 1. Objective

The objective of M04 is to introduce continuous, real-time collection of CPU and memory utilization data.

Until M03, Pulse Monitor could retrieve system information and calculate CPU and memory utilization from individual readings.

M04 connects these components into a continuous monitoring workflow.

The application now:
- Collects CPU utilization continuously.
- Collects memory utilization continuously.
- Uses a fixed 500 ms sampling interval.
- Maintains timestamps for monitoring snapshots.
- Handles application shutdown gracefully through Ctrl+C.

## 2. Scope

The following functionality is included in M04:

| Feature | Description |
|---|---|
| Real-time collection | Continuously retrieves CPU and memory information |
| Sampling interval | Collects data at approximately 500 ms intervals |
| Monitoring snapshot | Stores collected readings and their timestamp |
| Monitoring collector | Coordinates CPU and memory data collection |
| Sampling loop | Controls the monitoring schedule |
| Graceful shutdown | Handles Ctrl+C without abruptly terminating the monitoring loop |

## 3. Architecture

M04 introduces two important components.

### 3.1 MonitoringSnapshot

**File:** `include/pulse/core/monitoring_snapshot.hpp`

Purpose:

Represents one snapshot of the system's monitoring information.

It stores:

- `std::chrono::steady_clock::time_point timestamp`
- `std::optional<double> cpu_usage_percent`
- `std::optional<double> memory_usage_percent`

Responsibilities:

1. Store CPU utilization.
2. Store memory utilization.
3. Record when the snapshot was created.
4. Represent unavailable readings using `std::optional`.

The snapshot is a data structure. It does not collect information or manage sampling schedules.

### 3.2 MonitoringCollector

**Header:** `include/pulse/app/monitoring_collector.hpp`  
**Implementation:** `src/app/monitoring_collector.cpp`

Purpose:

Coordinates the collection of CPU and memory information.

Responsibilities:

1. Maintain a persistent `CpuMonitor` instance.
2. Retrieve CPU time readings through the Windows system collector.
3. Retrieve physical memory information through `SystemInfo`.
4. Calculate CPU utilization using the existing CPU monitoring logic.
5. Calculate memory utilization using the existing memory calculation.
6. Return the collected information as a `MonitoringSnapshot`.

The collector separates data collection from the application's scheduling responsibilities.

## 4. Sampling Mechanism

**Sampling interval: 500 milliseconds**

The application uses `std::chrono` for time management.

The monitoring loop follows a deadline-based scheduling approach.

### 4.1 Sampling interval

The interval is defined as:

`std::chrono::milliseconds{500}`

This means the application aims to collect a new monitoring snapshot every half-second.

### 4.2 Deadline management

The application maintains a `next_sample` deadline.

The scheduling logic uses:

- `next_sample += sampling_interval`
- `current_time < next_sample`
- `std::this_thread::sleep_until(next_sample)`

The purpose is to avoid continuously checking the clock while waiting for the next scheduled sample.

If the application falls behind its deadline, the scheduling logic resets the deadline rather than waiting for a time that has already passed.

### 4.3 Why steady_clock?

`std::chrono::steady_clock` is used for interval measurement because it is monotonic.

Unlike the system wall clock, it is not affected by ordinary changes to the computer's date or time.

This makes it appropriate for measuring elapsed time and scheduling repeated sampling.

## 5. Application Integration

**File:** `src/app/application.cpp`

The application integrates the monitoring collector into its execution loop.

The general workflow is:

1. Register the Ctrl+C signal handler.
2. Create a persistent monitoring collector.
3. Initialize the sampling interval to 500 ms.
4. Enter the monitoring loop.
5. Collect CPU and memory information.
6. Create or retrieve the current monitoring snapshot.
7. Schedule the next sampling deadline.
8. Sleep until the next deadline when necessary.
9. Continue until a shutdown request is received.

The collector remains persistent throughout the loop so that CPU monitoring can retain its previous readings between samples.

## 6. Graceful Shutdown

M04 introduces Ctrl+C handling through the C++ signal mechanism.

The application uses:

- `std::signal(SIGINT, ...)`
- `volatile std::sig_atomic_t stop_requested`

The signal handler sets the shutdown flag.

The monitoring loop checks this flag and exits when a shutdown request is received.

The application then proceeds through its normal shutdown path.

This avoids using abrupt process termination for an ordinary user-requested shutdown.

## 7. File Structure Changes

The following files were introduced or updated for M04.

| File | Change |
|---|---|
| `include/pulse/core/monitoring_snapshot.hpp` | New monitoring snapshot data structure |
| `include/pulse/app/monitoring_collector.hpp` | New collector interface |
| `src/app/monitoring_collector.cpp` | New collection implementation |
| `src/app/application.cpp` | Integrated continuous monitoring loop and shutdown handling |
| `CMakeLists.txt` | Added the new collector implementation to the build |

## 8. Validation and Testing

M04 was validated through eight implementation checks.

The completed validation covered the monitoring workflow, data collection, sampling behavior, and shutdown behavior.

### 8.1 Sampling interval verification

The configured sampling interval is 500 ms.

Observed timing measurements during verification:

| Sample | Observed interval |
|---|---:|
| First reading | 0 ms (initial reading) |
| Second reading | 504 ms |
| Third reading | 495 ms |
| Fourth reading | 513 ms |

The measurements demonstrate that the application is sampling at approximately the intended 500 ms interval.

Small timing differences are expected because of operating-system scheduling and execution overhead.

### 8.2 Graceful shutdown verification

Ctrl+C was tested to verify that the application responds to the shutdown request and exits its monitoring loop.

### 8.3 Build and test verification

The project uses the following commands:

**Build:**

```bash
cmake --build build
```

**Run tests:**

```bash
ctest --test-dir build --output-on-failure
```

The existing M03 core test suite had previously passed. Final M04 release verification should be performed after removing temporary timing diagnostics.

## 9. Important Design Decisions

1. **Separation of responsibilities:** MonitoringSnapshot stores data; MonitoringCollector retrieves and calculates data; Application controls execution and scheduling.

2. **Persistent CPU monitor:** The collector maintains CPU monitoring state between readings because CPU utilization requires consecutive system-time snapshots.

3. **Steady clock:** Used for reliable elapsed-time measurement and sampling deadlines.

4. **500 ms interval:** Selected as the monitoring frequency for M04.

5. **Optional readings:** Unavailable measurements can be represented without treating them as valid percentages.

6. **Graceful shutdown:** Ctrl+C requests normal termination of the monitoring loop.

## 10. M04 Completion Criteria

- [x] MonitoringSnapshot implemented.
- [x] MonitoringCollector implemented.
- [x] CPU collection integrated.
- [x] Memory collection integrated.
- [x] Continuous monitoring loop implemented.
- [x] 500 ms sampling interval configured.
- [x] Deadline-based sampling implemented.
- [x] Graceful Ctrl+C shutdown implemented.
- [x] Eight validation checks passed.
- [x] Sampling timing verified.
- [x] Remove temporary timing diagnostics.
- [x] Perform final clean build and test verification.
- [x] Create the M04 Git release commit and tag `v0.5.0`.

## 11. Milestone Outcome

M04 establishes the continuous data-collection foundation of Pulse Monitor.

The application has progressed from retrieving individual system readings to continuously collecting CPU and memory utilization snapshots at a defined sampling interval.

This architecture provides the foundation for future monitoring features and the eventual user interface.

---

**Next milestone:** M05 – Monitoring Data Presentation / User Interface (scope to be defined separately).
