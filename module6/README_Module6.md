# Module 6 — C++ AI Inference Engine

Builds a reusable C++17 ONNX Runtime engine for the existing FP32 SSDLite MobileNetV3 model.
It accepts RGB CHW float32 input in [0,1] with shape 3x320x320 and returns boxes, scores and
COCO class IDs. The demo reads an image with OpenCV and reuses the Module 3 preprocessor.

The demo prints model-returned box coordinates as-is; it does not rescale them to the original
image or add another NMS stage. INT8 remains experimental until accuracy is evaluated.
Colab CPU results validate software integration, not Qualcomm hardware performance.
