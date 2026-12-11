#pragma once

#include <opencv2/core.hpp>

#include <vector>

namespace edgepilot::video {

struct PreprocessedFrame {
    int channels = 3;
    int height = 320;
    int width = 320;
    // RGB, channel-first (CHW), float32 values normalized to [0, 1].
    std::vector<float> data;
};

class Preprocessor {
public:
    explicit Preprocessor(int target_width = 320, int target_height = 320);

    // Input is an OpenCV BGR frame. Output is RGB, CHW, float32 in [0, 1].
    PreprocessedFrame process(const cv::Mat& frame_bgr) const;

private:
    int target_width_;
    int target_height_;
};

}  // namespace edgepilot::video
