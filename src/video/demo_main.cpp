#include "video/preprocessor.h"
#include "video/video_reader.h"

#include <algorithm>
#include <iostream>
#include <limits>
#include <string>

int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cerr << "Usage: video_preprocessing_demo <video_path> [max_frames]\n";
        return 2;
    }

    const std::string video_path = argv[1];
    const int max_frames = (argc >= 3) ? std::stoi(argv[2]) : 0;

    edgepilot::video::VideoReader reader(video_path);
    if (!reader.isOpened()) {
        std::cerr << "ERROR: Could not open video: " << video_path << '\n';
        return 1;
    }

    edgepilot::video::Preprocessor preprocessor(320, 320);

    std::cout << "Input video: " << video_path << '\n';
    std::cout << "Source dimensions: "
              << reader.frameWidth() << "x" << reader.frameHeight() << '\n';
    std::cout << "Source FPS: " << reader.fps() << '\n';

    int processed_frames = 0;
    cv::Mat frame;

    while ((max_frames <= 0 || processed_frames < max_frames) &&
           reader.readNext(frame)) {
        const auto processed = preprocessor.process(frame);

        const auto minmax = std::minmax_element(
            processed.data.begin(), processed.data.end()
        );

        if (processed.data.size() !=
            static_cast<std::size_t>(3 * 320 * 320)) {
            std::cerr << "ERROR: Unexpected preprocessed tensor size.\n";
            return 1;
        }

        if (*minmax.first < 0.0f || *minmax.second > 1.0f) {
            std::cerr << "ERROR: Preprocessed values outside [0, 1].\n";
            return 1;
        }

        ++processed_frames;
    }

    reader.release();

    std::cout << "Processed frames: " << processed_frames << '\n';
    std::cout << "Output tensor: [1, 3, 320, 320] (RGB, float32, [0,1])\n";

    if (processed_frames == 0) {
        std::cerr << "ERROR: No frames were processed.\n";
        return 1;
    }

    std::cout << "Video preprocessing test: PASSED\n";
    return 0;
}
