#pragma once

#include <cstdint>

namespace edgepilot {

struct CpuStats {
    std::uint64_t total = 0;
    std::uint64_t idle = 0;
};

struct SystemResourceSnapshot {
    double cpu_usage_percent = 0.0;
    std::uint64_t ram_total_mb = 0;
    std::uint64_t ram_available_mb = 0;
    double ram_used_percent = 0.0;
};

class ResourceMonitor {
public:
    // Samples CPU counters twice, with the requested interval between readings.
    // Reads RAM from /proc/meminfo. Intended for Linux systems.
    SystemResourceSnapshot sample(int interval_ms = 500) const;

private:
    static CpuStats readCpuStats();
    static void readMemoryStats(std::uint64_t& total_kb,
                                std::uint64_t& available_kb);
};

} // namespace edgepilot
