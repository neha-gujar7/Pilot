# EdgePilot
### Resource-Aware Adaptive AI Inference Runtime for Linux Edge Devices

EdgePilot is a C++17-based adaptive AI inference runtime designed to demonstrate resource-aware model selection on Linux edge environments.

It integrates resource monitoring, adaptive scheduling, and ONNX Runtime inference to select between FP32 and INT8 model variants based on system resource conditions.

## 1. Project Objectives

- Integrate ONNX-based AI inference into a C++17 runtime.
- Support FP32 and INT8 model variants.
- Monitor CPU and RAM utilization.
- Dynamically select models based on resource conditions.
- Execute the selected model through the C++ inference engine.
- Validate adaptive model selection under normal and CPU-stress conditions.

## 2. System Architecture

    EdgePilot Runtime
           |
           v
    Resource Monitoring
       /         \
    CPU Usage   RAM Usage
       \         /
           |
           v
    Adaptive Scheduler
           |
      Model Selection
        /       \
      FP32      INT8
       \         /
           |
           v
    C++ Inference Engine
           |
           v
    Detection Results
           |
           v
    Runtime Benchmark Logs

## 3. Core Modules

| Module | Responsibility |
|---|---|
| Modules 1–4 | Project infrastructure and supporting components |
| Module 5 | Adaptive scheduling and model selection |
| Module 6 | C++ ONNX inference engine |
| Module 7 | Integrated adaptive runtime |
| Module 8 | Validation and benchmarking |

### Adaptive Scheduler

The scheduler considers CPU utilization, RAM utilization and task accuracy requirements.

- Select FP32 when accuracy is marked critical.
- Select INT8 when CPU utilization is at least 75% or RAM utilization is at least 80%.
- Otherwise, select FP32.

### Inference Engine

- Architecture: SSDLite320_MobileNet_V3_Large
- Input shape: [1, 3, 320, 320]
- Layout: NCHW
- Color: RGB
- Data type: float32
- Normalization: [0, 1]

## 4. Model Optimization

| Metric | FP32 | INT8 |
|---|---:|---:|
| Model size | 13.633 MB | 5.037 MB |
| Status | Validated | Prototype |

**Model size reduction: 63.05%**

INT8 remains experimental. Size reduction does not establish equivalent detection accuracy.

## 5. Real-Image Validation

Two images were evaluated:

- bus.jpg
- zidane.jpg

| Metric | Result |
|---|---:|
| Images evaluated | 2 |
| FP32 detections | 6 |
| INT8 detections | 6 |
| Matched detections | 6 |
| Combined mean IoU | 0.8872 |

This measures agreement between INT8 and FP32 predictions, not ground-truth accuracy.

## 6. Adaptive Runtime Results

| Test condition | Scheduler selection | Actual execution |
|---|---|---|
| Normal CPU | FP32: 10 | FP32: 10 |
| CPU stress | INT8: 10 | INT8: 10 |

Mean inference times:

- Normal CPU / FP32: 285.36 ms
- CPU stress / INT8: 261.54 ms

These tests ran under different CPU conditions. They do not establish an INT8 speedup.

## 7. Benchmark Reports

Location: benchmarks/results/

- fp32_vs_int8_prototype.json
- fp32_vs_int8_real_image_validation.json
- edgepilot_consolidated_benchmark_report.json

## 8. Development Environment

- Google Colab
- Linux
- C++17
- GCC 13.3.0
- CMake 3.31.10
- Python 3.13.18
- ONNX Runtime 1.32.0
- OpenCV
- NumPy
- Pillow

Validation was performed using CPU execution.

## 9. Running the Adaptive Runtime

Executable:

module7/build_adaptive/edgepilot_runtime

Usage:

    edgepilot_runtime <video_path> <fp32_onnx_path> <int8_onnx_path> [max_frames]

Example:

    ./edgepilot_runtime test_data/videos/edgepilot_synthetic_test.mp4 models/fp32/ssdlite_mobilenet_v3_fp32.onnx models/int8/ssdlite_mobilenet_v3_int8_prototype.onnx 10

The executable and runtime dependencies must be available in the execution environment.

## 10. Model Registry

Location: models/model_registry.json

Current status:

- FP32: Validated
- INT8: Prototype
- Real-image validation: Preliminary validation passed
- INT8 accuracy verified: False

## 11. Limitations

- Only two real images were evaluated.
- No ground-truth accuracy evaluation was performed.
- INT8 accuracy is not verified.
- INT8 calibration used only two images.
- Performance measurements used different CPU conditions.
- Qualcomm hardware testing has not been performed.
- Production deployment has not been established.

## 12. Future Work

1. Evaluate models on a larger annotated dataset.
2. Improve INT8 calibration with representative images.
3. Benchmark both models under identical conditions.
4. Validate on actual Qualcomm edge hardware.
5. Evaluate power consumption, latency and memory usage.

## 13. Project Backup

Verified backup:

backups/final_project_backup_20261212_180246

- Original files: 287
- Backup files: 287
- Missing files: 0
- Extra files: 0

## Project Status

Engineering validation completed with documented limitations.

EdgePilot demonstrates an integrated C++ inference workflow with resource-aware adaptive model selection and preliminary FP32/INT8 validation. It is not yet a production-certified or Qualcomm-hardware-validated deployment.
