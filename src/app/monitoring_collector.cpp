
#include <chrono>

#include "pulse/app/monitoring_collector.hpp"
#include "pulse/core/memory_monitor.hpp"
#include "pulse/core/system_info.hpp"
#include "pulse/platform/windows/windows_system.hpp"

namespace pulse::app
{
    core::MonitoringSnapshot MonitoringCollector::collect()
    {
        core::MonitoringSnapshot snapshot{};

        snapshot.timestamp = std::chrono::steady_clock::now();

        // Collect and calculate CPU utilization.
        const auto cpu_times =
            platform::windows::get_cpu_times();

        if (cpu_times.has_value())
        {
            snapshot.cpu_usage = cpu_monitor_.update(*cpu_times);
        }

        // Collect and calculate memory utilization.
        const auto memory_info =
            core::SystemInfo::get_memory_info();

        if (memory_info.has_value())
        {
            snapshot.memory_usage =
                core::calculate_memory_usage(*memory_info);
        }

        return snapshot;
    }
}
