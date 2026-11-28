cmake_minimum_required(VERSION 3.20)

project(PulseMonitor
    VERSION 0.4.0
    LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(PulseMonitor
    src/main.cpp
    src/app/application.cpp
    src/app/monitoring_collector.cpp

    # Core
    src/core/system_info.cpp
    src/core/cpu_monitor.cpp
    src/core/memory_monitor.cpp

    # Windows platform
    src/platform/windows/windows_system.cpp
)

target_include_directories(PulseMonitor
    PRIVATE include
)

if(MSVC)
    target_compile_options(PulseMonitor PRIVATE /W4)
else()
    target_compile_options(PulseMonitor PRIVATE 
        -Wall
        -Wextra
        -Wpedantic
    )
endif()

enable_testing()

add_executable(PulseMonitorCoreTests
    tests/core_monitor_tests.cpp
    src/core/cpu_monitor.cpp
    src/core/memory_monitor.cpp
)

target_include_directories(PulseMonitorCoreTests
    PRIVATE include
)

add_test(
    NAME PulseMonitorCoreTests
    COMMAND PulseMonitorCoreTests
)
