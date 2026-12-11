#include "monitoring/resource_monitor.h"

#include <exception>
#include <iomanip>
#include <iostream>

int main() {
    try {
        edgepilot::ResourceMonitor monitor;

        std::cout << "EdgePilot Resource Monitor (Linux /proc)\n";
        std::cout << "Sampling CPU over 500 ms...\n";

        const auto stats = monitor.sample(500);

        std::cout << std::fixed << std::setprecision(2);
        std::cout << "CPU usage: " << stats.cpu_usage_percent << "%\n";
        std::cout << "RAM total: " << stats.ram_total_mb << " MB\n";
        std::cout << "RAM available: " << stats.ram_available_mb << " MB\n";
        std::cout << "RAM used: " << stats.ram_used_percent << "%\n";
        std::cout << "Resource monitoring test: PASSED\n";
        return 0;
    } catch (const std::exception& ex) {
        std::cerr << "Resource monitoring failed: " << ex.what() << '\n';
        return 1;
    }
}
