#include "scheduler/adaptive_scheduler.h"
#include <stdexcept>
#include <utility>
namespace edgepilot {
AdaptiveScheduler::AdaptiveScheduler(SchedulerConfig config) : config_(config) {
    if (config_.starvation_aging_interval_ms == 0)
        throw std::invalid_argument("aging interval must be greater than zero");
}
void AdaptiveScheduler::submit(Task task) {
    if (task.id.empty()) throw std::invalid_argument("Task id cannot be empty");
    if (task.priority < 0) throw std::invalid_argument("Task priority cannot be negative");
    if (task.estimated_runtime_ms == 0) task.estimated_runtime_ms = 1;
    std::lock_guard<std::mutex> lock(mutex_);
    pending_.push_back(std::move(task));
}
double AdaptiveScheduler::score(const Task& task, std::uint64_t now_ms) const {
    const auto waited = now_ms > task.submitted_at_ms ? now_ms - task.submitted_at_ms : 0;
    const double aging = static_cast<double>(waited / config_.starvation_aging_interval_ms)
                         * config_.aging_bonus_per_interval;
    double urgency = 0.0;
    if (task.deadline_at_ms > 0) {
        if (now_ms >= task.deadline_at_ms) urgency = 1000.0;
        else if (config_.deadline_warning_window_ms > 0) {
            const auto remaining = task.deadline_at_ms - now_ms;
            if (remaining <= config_.deadline_warning_window_ms)
                urgency = 50.0 * (1.0 - static_cast<double>(remaining) /
                                  static_cast<double>(config_.deadline_warning_window_ms));
        }
    }
    return task.priority * 100.0 + aging + urgency;
}
ModelVariant AdaptiveScheduler::chooseModel(const Task& task, const ResourceSnapshot& r) const {
    if (task.accuracy_critical) return ModelVariant::FP32;
    const bool pressure = r.cpu_usage_percent >= config_.high_cpu_threshold_percent ||
                          r.ram_used_percent >= config_.high_ram_threshold_percent;
    return pressure ? ModelVariant::INT8 : ModelVariant::FP32;
}
std::optional<ScheduledTask> AdaptiveScheduler::next(const ResourceSnapshot& resources,
                                                       std::uint64_t now_ms) {
    std::lock_guard<std::mutex> lock(mutex_);
    if (pending_.empty()) return std::nullopt;
    auto best = pending_.begin();
    double best_score = score(*best, now_ms);
    for (auto it = pending_.begin() + 1; it != pending_.end(); ++it) {
        const double candidate = score(*it, now_ms);
        if (candidate > best_score) { best = it; best_score = candidate; }
    }
    Task selected = *best;
    const ModelVariant selected_model = chooseModel(selected, resources);
    pending_.erase(best);

    const bool at_risk = selected.deadline_at_ms > 0 &&
        (now_ms >= selected.deadline_at_ms ||
         selected.deadline_at_ms - now_ms <= selected.estimated_runtime_ms);

    return ScheduledTask{
        std::move(selected),
        selected_model,
        best_score,
        at_risk
    };
}
std::size_t AdaptiveScheduler::pendingCount() const {
    std::lock_guard<std::mutex> lock(mutex_); return pending_.size();
}
bool AdaptiveScheduler::empty() const { return pendingCount() == 0; }
}
