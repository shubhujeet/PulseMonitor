#include <cstdint>
#include <optional>
#include <windows.h>

#include "pulse/platform/windows/windows_system.hpp"

namespace
{
    std::uint64_t filetime_to_uint64(const FILETIME& time) noexcept
    {
        const auto high =
            static_cast<std::uint64_t>(time.dwHighDateTime);

        const auto low =
            static_cast<std::uint64_t>(time.dwLowDateTime);

        return (high << 32U) | low;
    }
}

namespace pulse::platform::windows
{
    std::optional<core::CpuTimes> get_cpu_times()
    {
        FILETIME idle_time{};
        FILETIME kernel_time{};
        FILETIME user_time{};

        if (!GetSystemTimes(
                &idle_time,
                &kernel_time,
                &user_time))
        {
            return std::nullopt;
        }

        return core::CpuTimes{
            filetime_to_uint64(idle_time),
            filetime_to_uint64(kernel_time),
            filetime_to_uint64(user_time)
        };
    }
}