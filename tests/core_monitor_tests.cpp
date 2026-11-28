#include <cmath>
#include <cstdlib>
#include <iostream>

#include "pulse/core/cpu_monitor.hpp"
#include "pulse/core/memory_monitor.hpp"

namespace
{
    bool test_cpu_first_reading()
    {
        pulse::core::CpuMonitor monitor;

        const pulse::core::CpuTimes reading{
            100, 200, 100
        };

        return !monitor.update(reading).has_value();
    }

    bool test_cpu_usage_calculation()
    {
        pulse::core::CpuMonitor monitor;

        const pulse::core::CpuTimes first{
            100, 200, 100
        };

        const pulse::core::CpuTimes second{
            125, 250, 150
        };

        monitor.update(first);

        const auto result = monitor.update(second);

        return result.has_value() &&
               std::abs(*result - 75.0) < 0.001;
    }

    bool test_memory_usage_calculation()
    {
        const pulse::core::MemoryInfo memory{
            16000, 4000
        };

        const auto result =
            pulse::core::calculate_memory_usage(memory);

        return result.has_value() &&
               std::abs(*result - 75.0) < 0.001;
    }

    bool test_invalid_memory_data()
    {
        const pulse::core::MemoryInfo memory{
            0, 0
        };

        return !pulse::core::calculate_memory_usage(memory)
                    .has_value();
    }


    bool test_cpu_counter_rollback()
    {
        pulse::core::CpuMonitor monitor;

        const pulse::core::CpuTimes first{
            100, 200, 100
        };

        const pulse::core::CpuTimes second{
            90, 250, 150
        };

        monitor.update(first);

        return !monitor.update(second).has_value();
    }

    bool test_cpu_zero_delta()
    {
        pulse::core::CpuMonitor monitor;

        const pulse::core::CpuTimes reading{
            100, 200, 100
        };

        monitor.update(reading);

        return !monitor.update(reading).has_value();
    }

    bool test_cpu_invalid_idle_delta()
    {
        pulse::core::CpuMonitor monitor;

        const pulse::core::CpuTimes first{
            100, 200, 100
        };

        const pulse::core::CpuTimes second{
            150, 220, 110
        };

        monitor.update(first);

        return !monitor.update(second).has_value();
    }

    bool test_memory_available_exceeds_total()
    {
        const pulse::core::MemoryInfo memory{
            8000, 10000
        };

        return !pulse::core::calculate_memory_usage(memory)
                    .has_value();
    }

}


int main()
{
    int failed_tests = 0;

    const auto run_test =
        [&failed_tests](const char* name, bool passed)
        {
            std::cout << (passed ? "[PASS] " : "[FAIL] ")
                      << name << '\n';

            if (!passed)
            {
                ++failed_tests;
            }
        };

    run_test(
        "CPU first reading",
        test_cpu_first_reading());

    run_test(
        "CPU utilization calculation",
        test_cpu_usage_calculation());

    run_test(
        "Memory utilization calculation",
        test_memory_usage_calculation());

    run_test(
        "Invalid memory data",
        test_invalid_memory_data());

    // Loop Testing
    run_test(
        "CPU counter rollback",
        test_cpu_counter_rollback());

    run_test(
        "CPU zero delta",
        test_cpu_zero_delta());

    run_test(
        "CPU invalid idle delta",
        test_cpu_invalid_idle_delta());

    run_test(
        "Memory available exceeds total",
        test_memory_available_exceeds_total());


    return failed_tests == 0
        ? EXIT_SUCCESS
        : EXIT_FAILURE;
}