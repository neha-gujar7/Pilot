#pragma once

#include <opencv2/core.hpp>
#include <opencv2/videoio.hpp>

#include <string>

namespace edgepilot::video {

class VideoReader {
public:
    explicit VideoReader(const std::string& video_path);
    ~VideoReader();

    VideoReader(const VideoReader&) = delete;
    VideoReader& operator=(const VideoReader&) = delete;

    bool isOpened() const;
    bool readNext(cv::Mat& frame_bgr);
    double fps() const;
    int frameWidth() const;
    int frameHeight() const;
    void release();

private:
    cv::VideoCapture capture_;
};

}  // namespace edgepilot::video
