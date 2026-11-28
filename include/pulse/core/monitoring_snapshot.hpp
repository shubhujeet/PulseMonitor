
#pragma once

#include <chrono>
#include <optional>

namespace pulse::core
{
    struct MonitoringSnapshot
    {
        std::chrono::steady_clock::time_point timestamp{};

        std::optional<double> cpu_usage{};

        std::optional<double> memory_usage{};
    };
}
