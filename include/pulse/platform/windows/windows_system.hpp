#pragma once

#include <optional>

#include "pulse/core/cpu_times.hpp"

namespace pulse::platform::windows
{
    std::optional<core::CpuTimes> get_cpu_times();
}