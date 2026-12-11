#include "video/preprocessor.h"

#include <opencv2/imgproc.hpp>

#include <stdexcept>

namespace edgepilot::video {

Preprocessor::Preprocessor(int target_width, int target_height)
    : target_width_(target_width), target_height_(target_height) {
    if (target_width_ <= 0 || target_height_ <= 0) {
        throw std::invalid_argument("Target dimensions must be positive.");
    }
}

PreprocessedFrame Preprocessor::process(const cv::Mat& frame_bgr) const {
    if (frame_bgr.empty()) {
        throw std::invalid_argument("Cannot preprocess an empty frame.");
    }
    if (frame_bgr.channels() != 3) {
        throw std::invalid_argument("Expected a 3-channel BGR frame.");
    }

    cv::Mat resized_bgr;
    cv::resize(
        frame_bgr,
        resized_bgr,
        cv::Size(target_width_, target_height_),
        0.0,
        0.0,
        cv::INTER_LINEAR
    );

    cv::Mat rgb;
    cv::cvtColor(resized_bgr, rgb, cv::COLOR_BGR2RGB);

    cv::Mat float_rgb;
    rgb.convertTo(float_rgb, CV_32FC3, 1.0 / 255.0);

    PreprocessedFrame output;
    output.channels = 3;
    output.height = target_height_;
    output.width = target_width_;
    output.data.resize(
        static_cast<std::size_t>(3 * target_height_ * target_width_)
    );

    // Convert HWC interleaved OpenCV data to CHW contiguous layout.
    for (int y = 0; y < target_height_; ++y) {
        const cv::Vec3f* row = float_rgb.ptr<cv::Vec3f>(y);
        for (int x = 0; x < target_width_; ++x) {
            const std::size_t pixel =
                static_cast<std::size_t>(y * target_width_ + x);
            output.data[pixel] = row[x][0];  // R
            output.data[static_cast<std::size_t>(target_height_ * target_width_) + pixel] = row[x][1];  // G
            output.data[static_cast<std::size_t>(2 * target_height_ * target_width_) + pixel] = row[x][2];  // B
        }
    }

    return output;
}

}  // namespace edgepilot::video
