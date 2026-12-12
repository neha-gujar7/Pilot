#include "monitoring/resource_monitor.h"

#include <chrono>
#include <fstream>
#include <stdexcept>
#include <string>
#include <thread>

namespace edgepilot {

CpuStats ResourceMonitor::readCpuStats() {
    std::ifstream file("/proc/stat");
    if (!file) {
        throw std::runtime_error("Could not open /proc/stat (Linux required).");
    }

    std::string label;
    CpuStats stats;
    std::uint64_t user = 0, nice = 0, system = 0, idle = 0;
    std::uint64_t iowait = 0, irq = 0, softirq = 0, steal = 0;

    file >> label >> user >> nice >> system >> idle
         >> iowait >> irq >> softirq >> steal;

    if (!file || label != "cpu") {
        throw std::runtime_error("Could not parse aggregate CPU line in /proc/stat.");
    }

    stats.idle = idle + iowait;
    stats.total = user + nice + system + idle + iowait + irq + softirq + steal;
    return stats;
}

void ResourceMonitor::readMemoryStats(std::uint64_t& total_kb,
                                      std::uint64_t& available_kb) {
    std::ifstream file("/proc/meminfo");
    if (!file) {
        throw std::runtime_error("Could not open /proc/meminfo (Linux required).");
    }

    total_kb = 0;
    available_kb = 0;
    std::string key, unit;
    std::uint64_t value = 0;

    while (file >> key >> value >> unit) {
        if (key == "MemTotal:") total_kb = value;
        if (key == "MemAvailable:") available_kb = value;
    }

    if (total_kb == 0) {
        throw std::runtime_error("MemTotal was not found in /proc/meminfo.");
    }
    // Fallback for older kernels where MemAvailable is absent.
    if (available_kb == 0) {
        file.clear();
        file.seekg(0);
        std::uint64_t free_kb = 0, buffers_kb = 0, cached_kb = 0;
        while (file >> key >> value >> unit) {
            if (key == "MemFree:") free_kb = value;
            if (key == "Buffers:") buffers_kb = value;
            if (key == "Cached:") cached_kb = value;
        }
        available_kb = free_kb + buffers_kb + cached_kb;
    }
}

SystemResourceSnapshot ResourceMonitor::sample(int interval_ms) const {
    if (interval_ms < 1) {
        throw std::invalid_argument("interval_ms must be at least 1.");
    }

    const CpuStats before = readCpuStats();
    std::this_thread::sleep_for(std::chrono::milliseconds(interval_ms));
    const CpuStats after = readCpuStats();

    const std::uint64_t total_delta = after.total - before.total;
    const std::uint64_t idle_delta = after.idle - before.idle;

    SystemResourceSnapshot result;
    if (total_delta > 0) {
        const double busy = static_cast<double>(total_delta - idle_delta);
        result.cpu_usage_percent = (busy / static_cast<double>(total_delta)) * 100.0;
    }

    std::uint64_t total_kb = 0, available_kb = 0;
    readMemoryStats(total_kb, available_kb);
    result.ram_total_mb = total_kb / 1024;
    result.ram_available_mb = available_kb / 1024;
    const std::uint64_t used_kb = total_kb > available_kb ? total_kb - available_kb : 0;
    result.ram_used_percent = (static_cast<double>(used_kb) /
                               static_cast<double>(total_kb)) * 100.0;
    return result;
}

} // namespace edgepilot
