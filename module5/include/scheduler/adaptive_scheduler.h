#pragma once
#include "scheduler/task.h"
#include <cstddef>
#include <mutex>
#include <optional>
#include <vector>
namespace edgepilot {
struct SchedulerConfig {
    double high_cpu_threshold_percent = 75.0;
    double high_ram_threshold_percent = 80.0;
    std::uint64_t starvation_aging_interval_ms = 5000;
    double aging_bonus_per_interval = 10.0;
    std::uint64_t deadline_warning_window_ms = 2000;
};
class AdaptiveScheduler {
public:
    explicit AdaptiveScheduler(SchedulerConfig config = {});
    void submit(Task task);
    std::optional<ScheduledTask> next(const ResourceSnapshot& resources, std::uint64_t now_ms);
    std::size_t pendingCount() const;
    bool empty() const;
private:
    double score(const Task& task, std::uint64_t now_ms) const;
    ModelVariant chooseModel(const Task& task, const ResourceSnapshot& resources) const;
    SchedulerConfig config_;
    mutable std::mutex mutex_;
    std::vector<Task> pending_;
};
}
