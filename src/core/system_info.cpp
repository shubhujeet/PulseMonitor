#include <windows.h>

#include "pulse/core/system_info.hpp"

namespace pulse::core
{
    std::uint32_t SystemInfo::get_logical_processor_count()
    {
        SYSTEM_INFO system_info{};

        GetSystemInfo(&system_info);

        return system_info.dwNumberOfProcessors;
    }

    std::optional<MemoryInfo> SystemInfo::get_memory_info()
    {
        MEMORYSTATUSEX statex{};

        statex.dwLength = sizeof(statex);

        if (!GlobalMemoryStatusEx(&statex))
        {
            return std::nullopt;
        }

        return MemoryInfo{
            statex.ullTotalPhys,
            statex.ullAvailPhys
        };
    }
}