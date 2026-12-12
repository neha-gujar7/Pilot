
#include <iostream>
#include <onnxruntime_cxx_api.h>

int main(int argc, char* argv[]) {
    if (argc < 2) return 1;

    Ort::Env env(ORT_LOGGING_LEVEL_WARNING, "EdgePilot");
    Ort::SessionOptions options;
    options.SetIntraOpNumThreads(2);

    Ort::Session session(env, argv[1], options);

    Ort::AllocatorWithDefaultOptions allocator;

    std::cout << "C++ ONNX Runtime test passed!\n";
    std::cout << "Inputs: " << session.GetInputCount() << "\n";
    std::cout << "Outputs: " << session.GetOutputCount() << "\n";

    auto input = session.GetInputNameAllocated(0, allocator);
    std::cout << "Input name: " << input.get() << "\n";

    for (size_t i = 0; i < session.GetOutputCount(); ++i) {
        auto name = session.GetOutputNameAllocated(i, allocator);
        std::cout << "Output " << i + 1 << ": " << name.get() << "\n";
    }

    return 0;
}
