#pragma once

namespace pulse::app
{
    class Application
    {
    public:
        // Constructor
        Application();

        // Desctructor
        ~Application();

        // Application etry operation
        void run();

    private:
        // Internal Lifecycle openrations
        void initialize();
        void shutdown() noexcept;

        // Internal application state
        bool initialized_;
    
    };
}