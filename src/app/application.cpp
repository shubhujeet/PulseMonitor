#include <chrono>
#include <iomanip>
#include <iostream>
#include <thread>

#include "pulse/app/application.hpp"
#include "pulse/core/cpu_monitor.hpp"
#include "pulse/core/memory_monitor.hpp"
#include "pulse/core/system_info.hpp"
#include "pulse/platform/windows/windows_system.hpp"

namespace pulse::app
{
    Application::Application()
        : initialized_(false)
    {
        std::cout << "Application object created.\n";
    }

    Application::~Application()
    {
        shutdown();
    }

    void Application::initialize()
    {
        if (initialized_)
        {
            return;
        }

        initialized_ = true;

        std::cout << "Initializing Pulse Monitor...\n";
    }

    void Application::run()
    {
        initialize();

        std::cout << "================================\n";
        std::cout << "         PULSE MONITOR\n";
        std::cout << "================================\n";

        std::cout << "Version: 0.4.0\n";
        std::cout << "Engine: C++20\n\n";

        std::cout << std::fixed << std::setprecision(2);

        // Processor information
        const auto processor_count =
            core::SystemInfo::get_logical_processor_count();

        std::cout << "Logical Processors: "
                  << processor_count << '\n';

        // CPU utilization
        core::CpuMonitor cpu_monitor;

        const auto first_cpu_reading =
            platform::windows::get_cpu_times();

        if (first_cpu_reading.has_value())
        {
            // Establish the initial CPU counter baseline.
            cpu_monitor.update(*first_cpu_reading);
        }

        // Wait to allow CPU counters to accumulate.
        std::this_thread::sleep_for(std::chrono::seconds{1});

        const auto second_cpu_reading =
            platform::windows::get_cpu_times();

        std::cout << "\nCPU Information:\n";

        if (second_cpu_reading.has_value())
        {
            const auto cpu_usage =
                cpu_monitor.update(*second_cpu_reading);

            if (cpu_usage.has_value())
            {
                std::cout << "CPU Utilization: "
                          << *cpu_usage << "%\n";
            }
            else
            {
                std::cout << "CPU Utilization: Unavailable\n";
            }
        }
        else
        {
            std::cout << "CPU Utilization: Unable to retrieve CPU times\n";
        }

        // Memory information
        const auto memory_info =
            core::SystemInfo::get_memory_info();

        std::cout << "\nMemory Information:\n";

        if (memory_info.has_value())
        {
            constexpr double BYTES_PER_GIB =
                1024.0 * 1024.0 * 1024.0;

            const double total_ram_gib =
                memory_info->total_physical_bytes / BYTES_PER_GIB;

            const double available_ram_gib =
                memory_info->available_physical_bytes / BYTES_PER_GIB;

            const double used_ram_gib =
                total_ram_gib - available_ram_gib;

            const auto memory_usage =
                core::calculate_memory_usage(*memory_info);

            std::cout << "Total Physical RAM: "
                      << total_ram_gib << " GiB\n";

            std::cout << "Available Physical RAM: "
                      << available_ram_gib << " GiB\n";

            std::cout << "Used Physical RAM: "
                      << used_ram_gib << " GiB\n";

            if (memory_usage.has_value())
            {
                std::cout << "Memory Utilization: "
                          << *memory_usage << "%\n";
            }
            else
            {
                std::cout << "Memory Utilization: Unavailable\n";
            }
        }
        else
        {
            std::cout << "Unable to retrieve memory information.\n";
        }

        std::cout << "\nApplication is running!\n";
    }

    void Application::shutdown() noexcept
    {
        if (!initialized_)
        {
            return;
        }

        std::cout << "Shutting down Pulse Monitor...\n";

        initialized_ = false;
    }
}