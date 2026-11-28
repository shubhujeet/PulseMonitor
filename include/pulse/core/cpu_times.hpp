#pragma once

#include <cstdint>

namespace pulse::core
{
    struct CpuTimes
    {
        std::uint64_t idle_time{};
        std::uint64_t kernel_time{};
        std::uint64_t user_time{};
    };
}