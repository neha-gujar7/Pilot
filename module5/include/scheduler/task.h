#pragma once
#include <cstdint>
#include <string>
namespace edgepilot {
enum class ModelVariant { FP32, INT8 };
struct Task {
    std::string id;
    int priority = 1;
    std::uint64_t submitted_at_ms = 0;
    std::uint64_t deadline_at_ms = 0;
    std::uint32_t estimated_runtime_ms = 1;
    bool accuracy_critical = false;
};
struct ResourceSnapshot { double cpu_usage_percent = 0.0; double ram_used_percent = 0.0; };
struct ScheduledTask {
    Task task;
    ModelVariant selected_model = ModelVariant::FP32;
    double scheduling_score = 0.0;
    bool deadline_at_risk = false;
};
}
