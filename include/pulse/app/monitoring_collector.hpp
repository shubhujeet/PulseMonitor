
#pragma once

#include "pulse/core/cpu_monitor.hpp"
#include "pulse/core/monitoring_snapshot.hpp"

namespace pulse::app
{
    class MonitoringCollector
    {
    public:
        core::MonitoringSnapshot collect();

    private:
        core::CpuMonitor cpu_monitor_;
    };
}
