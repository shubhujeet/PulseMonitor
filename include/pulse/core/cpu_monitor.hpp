#pragma once

#include <optional>

#include "pulse/core/cpu_times.hpp"

namespace pulse::core
{
    class CpuMonitor
    {
    public:
        std::optional<double> update(const CpuTimes& current_times);

    private:
        std::optional<CpuTimes> previous_times_;
    };
}