#include "video/video_reader.h"

#include <stdexcept>

namespace edgepilot::video {

VideoReader::VideoReader(const std::string& video_path) {
    capture_.open(video_path);
}

VideoReader::~VideoReader() {
    release();
}

bool VideoReader::isOpened() const {
    return capture_.isOpened();
}

bool VideoReader::readNext(cv::Mat& frame_bgr) {
    if (!capture_.isOpened()) {
        return false;
    }

    cv::Mat frame;
    if (!capture_.read(frame) || frame.empty()) {
        return false;
    }

    frame_bgr = frame;
    return true;
}

double VideoReader::fps() const {
    return capture_.get(cv::CAP_PROP_FPS);
}

int VideoReader::frameWidth() const {
    return static_cast<int>(capture_.get(cv::CAP_PROP_FRAME_WIDTH));
}

int VideoReader::frameHeight() const {
    return static_cast<int>(capture_.get(cv::CAP_PROP_FRAME_HEIGHT));
}

void VideoReader::release() {
    if (capture_.isOpened()) {
        capture_.release();
    }
}

}  // namespace edgepilot::video
