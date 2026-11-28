#pragma once

#include <optional>

#include "pulse/core/system_info.hpp"

namespace pulse::core
{
    std::optional<double> calculate_memory_usage(
        const MemoryInfo& memory_info) noexcept;
}