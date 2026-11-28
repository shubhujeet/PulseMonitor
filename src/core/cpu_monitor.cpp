#include "pulse/core/cpu_monitor.hpp"

namespace pulse::core
{
    std::optional<double> CpuMonitor::update(
        const CpuTimes& current_times)
    {
        if (!previous_times_.has_value())
        {
            previous_times_ = current_times;
            return std::nullopt;
        }

        const auto& previous = *previous_times_;

        if (current_times.idle_time < previous.idle_time ||
            current_times.kernel_time < previous.kernel_time ||
            current_times.user_time < previous.user_time)
        {
            previous_times_ = current_times;
            return std::nullopt;
        }

        const std::uint64_t idle_delta =
            current_times.idle_time - previous.idle_time;

        const std::uint64_t kernel_delta =
            current_times.kernel_time - previous.kernel_time;

        const std::uint64_t user_delta =
            current_times.user_time - previous.user_time;

        const std::uint64_t total_delta =
            kernel_delta + user_delta;

        previous_times_ = current_times;

        if (total_delta == 0 ||
            idle_delta > total_delta)
        {
            return std::nullopt;
        }

        const double cpu_usage =
            (static_cast<double>(total_delta - idle_delta) /
             static_cast<double>(total_delta)) * 100.0;

        return cpu_usage;
    }
}