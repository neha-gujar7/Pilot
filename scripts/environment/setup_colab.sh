#!/bin/bash
set -e

echo "=================================="
echo " EdgePilot Environment Setup"
echo "=================================="

# Check essential build tools
for tool in g++ cmake; do
    if ! command -v "$tool" >/dev/null 2>&1; then
        echo "Missing $tool. Installing build tools..."
        sudo apt-get update
        sudo apt-get install -y build-essential cmake
        break
    fi
done

# Check OpenCV C++ development package
OPENCV_CONFIG="/usr/lib/x86_64-linux-gnu/cmake/opencv4/OpenCVConfig.cmake"

if [ ! -f "$OPENCV_CONFIG" ]; then
    echo "OpenCV C++ development package missing."
    echo "Installing libopencv-dev..."
    sudo apt-get update
    sudo apt-get install -y libopencv-dev
else
    echo "OpenCV C++ development package already available."
fi

# Reuse existing ONNX Runtime C++ files
PROJECT_DIR="$(cd "$(dirname "$0")/../.." && pwd)"
ORT_DIR="$PROJECT_DIR/third_party/onnxruntime"

if [ ! -f "$ORT_DIR/include/onnxruntime_cxx_api.h" ] ||    [ ! -f "$ORT_DIR/lib/libonnxruntime.so" ]; then
    echo "ERROR: ONNX Runtime C++ files are missing."
    exit 1
fi

echo "ONNX Runtime C++ dependency found. Reusing existing files."

echo "=================================="
echo " Environment setup checks passed"
echo "=================================="
