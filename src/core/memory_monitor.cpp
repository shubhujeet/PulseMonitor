#include "pulse/core/memory_monitor.hpp"

namespace pulse::core
{
    std::optional<double> calculate_memory_usage(
        const MemoryInfo& memory_info) noexcept
    {
        if (memory_info.total_physical_bytes == 0 ||
            memory_info.available_physical_bytes >
                memory_info.total_physical_bytes)
        {
            return std::nullopt;
        }

        const std::uint64_t used_memory =
            memory_info.total_physical_bytes -
            memory_info.available_physical_bytes;

        const double memory_usage =
            (static_cast<double>(used_memory) /
             static_cast<double>(memory_info.total_physical_bytes))
            * 100.0;

        return memory_usage;
    }
}