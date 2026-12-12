
#include <algorithm>
#include <chrono>
#include <cstdint>
#include <iomanip>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

#include <opencv2/opencv.hpp>

#include "monitoring/resource_monitor.h"
#include "scheduler/adaptive_scheduler.h"
#include "runtime/inference_engine.h"

using Clock = std::chrono::steady_clock;

static uint64_t now_ms() {
    return static_cast<uint64_t>(
        std::chrono::duration_cast<std::chrono::milliseconds>(
            Clock::now().time_since_epoch()).count());
}

static std::vector<float> frame_to_chw_rgb(const cv::Mat& bgr) {
    cv::Mat resized, rgb, f32;
    cv::resize(bgr, resized, cv::Size(320, 320));
    cv::cvtColor(resized, rgb, cv::COLOR_BGR2RGB);
    rgb.convertTo(f32, CV_32FC3, 1.0 / 255.0);

    std::vector<float> chw(3 * 320 * 320);
    for (int y = 0; y < 320; ++y) {
        const cv::Vec3f* row = f32.ptr<cv::Vec3f>(y);
        for (int x = 0; x < 320; ++x) {
            const auto px = row[x];
            const size_t i = static_cast<size_t>(y) * 320 + x;
            chw[i] = px[0];
            chw[320 * 320 + i] = px[1];
            chw[2 * 320 * 320 + i] = px[2];
        }
    }
    return chw;
}

int main(int argc, char** argv) {
    if (argc < 4) {
        std::cerr << "Usage: edgepilot_runtime <video_path> <fp32_onnx_path> <int8_onnx_path> [max_frames] [--mode fp32|int8|adaptive]\n";
        return 2;
    }

    const std::string video_path = argv[1];
    const std::string fp32_model_path = argv[2];
    const std::string int8_model_path = argv[3];

    int max_frames = 12;
    std::string mode = "adaptive";

    for (int i = 4; i < argc; ++i) {
        const std::string arg = argv[i];

        if (arg == "--mode" && i + 1 < argc) {
            mode = argv[++i];
        } else {
            max_frames = std::stoi(arg);
        }
    }

    if (mode != "fp32" && mode != "int8" && mode != "adaptive") {
        throw std::invalid_argument("Mode must be fp32, int8, or adaptive");
    }

    cv::VideoCapture cap(video_path);
    if (!cap.isOpened()) throw std::runtime_error("Could not open input video: " + video_path);

    edgepilot::ResourceMonitor monitor;
    edgepilot::AdaptiveScheduler scheduler;
    edgepilot::runtime::InferenceEngine fp32_engine(fp32_model_path);
    edgepilot::runtime::InferenceEngine int8_engine(int8_model_path);

    int frame_index = 0;
    uint64_t total_detections = 0;
    double total_inference_ms = 0.0;
    std::vector<double> inference_latencies;
    std::string previous_model;
    int model_switches = 0;

    std::cout << "EdgePilot Module 7 runtime started\n";
    std::cout << "Execution mode: " << mode << "\n";

    cv::Mat frame;
    while (frame_index < max_frames && cap.read(frame)) {
        const auto resources = monitor.sample(100);
        const uint64_t submitted = now_ms();

        std::string scheduler_choice;

        if (mode == "fp32") {
            scheduler_choice = "FP32";
        } else if (mode == "int8") {
            scheduler_choice = "INT8";
        } else {
            edgepilot::Task task;
            task.id = "frame-" + std::to_string(frame_index);
            task.priority = 5;
            task.submitted_at_ms = submitted;
            task.deadline_at_ms = submitted + 1000;
            task.estimated_runtime_ms = 100;
            task.accuracy_critical = false;
            scheduler.submit(task);

            edgepilot::ResourceSnapshot scheduler_resources;
            scheduler_resources.cpu_usage_percent = resources.cpu_usage_percent;
            scheduler_resources.ram_used_percent = resources.ram_used_percent;

            auto scheduled = scheduler.next(scheduler_resources, now_ms());

            scheduler_choice = "FP32";
            if (scheduled.has_value()) {
                scheduler_choice =
                    (scheduled->selected_model == edgepilot::ModelVariant::FP32)
                    ? "FP32" : "INT8";
            }
        }

        const auto input = frame_to_chw_rgb(frame);
        const auto t0 = Clock::now();
        const auto detections = (scheduler_choice == "INT8")
            ? int8_engine.infer(input)
            : fp32_engine.infer(input);
        const std::string executed_model = scheduler_choice == "INT8" ? "INT8" : "FP32";
        const auto t1 = Clock::now();
        const double inference_ms =
            std::chrono::duration<double, std::milli>(t1 - t0).count();

        size_t above_threshold = 0;
        for (const auto& d : detections) if (d.score >= 0.25f) ++above_threshold;
        total_detections += above_threshold;
        total_inference_ms += inference_ms;
        inference_latencies.push_back(inference_ms);

        if (!previous_model.empty() && previous_model != executed_model) {
            ++model_switches;
        }
        previous_model = executed_model;

        std::cout << "frame=" << frame_index
                  << " scheduler_preference=" << scheduler_choice
                  << " executed=" << executed_model
                  << " cpu=" << std::fixed << std::setprecision(2)
                  << resources.cpu_usage_percent << "%"
                  << " ram=" << resources.ram_used_percent << "%"
                  << " inference_ms=" << inference_ms
                  << " detections_ge_0.25=" << above_threshold << "\n";
        ++frame_index;
    }

    if (frame_index == 0) throw std::runtime_error("No frames were read from the video.");
    std::vector<double> sorted_latencies = inference_latencies;
    std::sort(sorted_latencies.begin(), sorted_latencies.end());

    const size_t p95_index =
        (95 * sorted_latencies.size() + 99) / 100 - 1;
    const double p95_latency_ms = sorted_latencies[p95_index];

    std::cout << "\n========== EDGEPILOT BENCHMARK SUMMARY ==========\n";
    std::cout << "Mode: " << mode << "\n";
    std::cout << "Total Frames: " << frame_index << "\n";
    std::cout << "Average Inference Latency: "
              << total_inference_ms / frame_index << " ms\n";
    std::cout << "P95 Inference Latency: "
              << p95_latency_ms << " ms\n";
    std::cout << "Model Switches: " << model_switches << "\n";
    std::cout << "Total Detections (score >= 0.25): "
              << total_detections << "\n";
    std::cout << "=================================================\n";
    return 0;
}
