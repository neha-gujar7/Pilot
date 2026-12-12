
#include <iostream>
#include <vector>
#include <array>
#include <onnxruntime_cxx_api.h>

int main(int argc, char* argv[]) {
    if (argc < 2) return 1;

    Ort::Env env(ORT_LOGGING_LEVEL_WARNING, "EdgePilot");
    Ort::SessionOptions options;
    options.SetIntraOpNumThreads(2);

    Ort::Session session(env, argv[1], options);
    Ort::MemoryInfo memory = Ort::MemoryInfo::CreateCpu(
        OrtArenaAllocator, OrtMemTypeDefault
    );

    std::vector<float> input_data(1 * 3 * 320 * 320, 0.0f);
    std::array<int64_t, 4> input_shape = {1, 3, 320, 320};

    Ort::Value input_tensor = Ort::Value::CreateTensor<float>(
        memory, input_data.data(), input_data.size(),
        input_shape.data(), input_shape.size()
    );

    const char* input_names[] = {"images"};
    const char* output_names[] = {"boxes", "scores", "labels"};

    auto outputs = session.Run(
        Ort::RunOptions{nullptr},
        input_names, &input_tensor, 1,
        output_names, 3
    );

    std::cout << "C++ inference executed successfully!\n";

    for (size_t i = 0; i < outputs.size(); ++i) {
        auto shape = outputs[i].GetTensorTypeAndShapeInfo().GetShape();
        std::cout << output_names[i] << " shape: ";

        for (auto dim : shape) std::cout << dim << " ";
        std::cout << "\n";
    }

    return 0;
}
