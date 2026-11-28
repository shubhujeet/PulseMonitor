#pragma once

#include <cstdint>
#include <optional>

namespace pulse::core
{
    struct MemoryInfo
    {
        std::uint64_t total_physical_bytes;
        std::uint64_t available_physical_bytes;
    };

    class SystemInfo
    {
    public:
        static std::uint32_t get_logical_processor_count();

        static std::optional<MemoryInfo> get_memory_info();
    };
}