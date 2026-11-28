#include <chrono>
#include <iomanip>
#include <iostream>
#include <thread>
#include <csignal>

#include "pulse/app/application.hpp"
#include "pulse/core/cpu_monitor.hpp"
#include "pulse/core/memory_monitor.hpp"
#include "pulse/core/system_info.hpp"
#include "pulse/platform/windows/windows_system.hpp"
#include "pulse/app/monitoring_collector.hpp"

namespace
{
    volatile std::sig_atomic_t stop_requested = 0;

    void handle_interrupt(int)
    {
        stop_requested = 1;
    }
}

namespace pulse::app
{
    Application::Application()
        : initialized_(false)
    {
        std::cout << "Application object created.\n";
    }

    Application::~Application()
    {
        shutdown();
    }

    void Application::initialize()
    {
        if (initialized_)
        {
            return;
        }

        initialized_ = true;

        std::cout << "Initializing Pulse Monitor...\n";
    }

    void Application::run()
    {
        initialize();

        std::signal(SIGINT, handle_interrupt);

        constexpr auto sampling_interval =
            std::chrono::milliseconds{500};

        auto next_sample =
            std::chrono::steady_clock::now();

        MonitoringCollector collector;

    
        std::cout << "\nPulse Monitor is running.\n";
        std::cout << "Sampling interval: 500 ms\n";
        std::cout << "Press Ctrl+C to stop.\n\n";

        std::cout << std::fixed << std::setprecision(2);

        while (stop_requested == 0)
        {
            next_sample += sampling_interval;

            const auto snapshot = collector.collect();

            if (snapshot.cpu_usage.has_value())
            {
                std::cout << *snapshot.cpu_usage << "%";
            }
            else
            {
                std::cout << "Warming up...";
            }

            std::cout << " | Memory: ";

            if (snapshot.memory_usage.has_value())
            {
                std::cout << *snapshot.memory_usage << "%";
            }
            else
            {
                std::cout << "Unavailable";
            }

            std::cout << '\n';

            const auto current_time =
                std::chrono::steady_clock::now();

            if (current_time < next_sample)
            {
                std::this_thread::sleep_until(next_sample);
            }
            else
            {
                next_sample = current_time;
            }
        }

        std::cout << "\nStopping Pulse Monitor...\n";
    }

    void Application::shutdown() noexcept
    {
        if (!initialized_)
        {
            return;
        }

        std::cout << "Shutting down Pulse Monitor...\n";

        initialized_ = false;
    }
}