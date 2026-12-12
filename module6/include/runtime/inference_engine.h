#pragma once
#include <cstdint>
#include <memory>
#include <string>
#include <vector>
namespace edgepilot::runtime {
struct Detection {
    float x1=0, y1=0, x2=0, y2=0, score=0;
    std::int64_t class_id=0;
};
struct InferenceConfig {
    int intra_op_threads=2;
    float confidence_threshold=0.25f;
};
class InferenceEngine {
public:
    explicit InferenceEngine(const std::string& model_path, InferenceConfig config={});
    ~InferenceEngine();
    InferenceEngine(const InferenceEngine&)=delete;
    InferenceEngine& operator=(const InferenceEngine&)=delete;
    // RGB, CHW, float32 [0,1], exactly 3x320x320.
    std::vector<Detection> infer(const std::vector<float>& chw_rgb);
private:
    class Impl;
    std::unique_ptr<Impl> impl_;
    float confidence_threshold_=0.25f;
};
}
