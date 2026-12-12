#include "runtime/inference_engine.h"
#include <array>
#include <stdexcept>
#include <onnxruntime_cxx_api.h>
namespace edgepilot::runtime {
class InferenceEngine::Impl {
public:
    Impl(const std::string& path, int threads)
        : env(ORT_LOGGING_LEVEL_WARNING, "EdgePilot"), options(), session(nullptr) {
        if (threads < 1) throw std::invalid_argument("Thread count must be >= 1");
        options.SetIntraOpNumThreads(threads);
        options.SetGraphOptimizationLevel(GraphOptimizationLevel::ORT_ENABLE_ALL);
        session = Ort::Session(env, path.c_str(), options);
        if (session.GetInputCount()!=1 || session.GetOutputCount()!=3)
            throw std::runtime_error("Unexpected ONNX model interface");
    }
    Ort::Env env;
    Ort::SessionOptions options;
    Ort::Session session;
};
InferenceEngine::InferenceEngine(const std::string& path, InferenceConfig config)
    : impl_(std::make_unique<Impl>(path, config.intra_op_threads)),
      confidence_threshold_(config.confidence_threshold) {
    if (confidence_threshold_<0 || confidence_threshold_>1)
        throw std::invalid_argument("Confidence threshold must be in [0,1]");
}
InferenceEngine::~InferenceEngine()=default;
std::vector<Detection> InferenceEngine::infer(const std::vector<float>& input) {
    constexpr std::size_t expected=3u*320u*320u;
    if (input.size()!=expected) throw std::invalid_argument("Expected 3x320x320 float input");
    const std::array<int64_t,4> shape={1,3,320,320};
    auto memory=Ort::MemoryInfo::CreateCpu(OrtArenaAllocator, OrtMemTypeDefault);
    auto tensor=Ort::Value::CreateTensor<float>(
        memory, const_cast<float*>(input.data()), input.size(), shape.data(), shape.size());
    const char* in_names[]={"images"};
    const char* out_names[]={"boxes","scores","labels"};
    auto out=impl_->session.Run(Ort::RunOptions{nullptr},in_names,&tensor,1,out_names,3);
    auto bs=out[0].GetTensorTypeAndShapeInfo().GetShape();
    auto ss=out[1].GetTensorTypeAndShapeInfo().GetShape();
    auto ls=out[2].GetTensorTypeAndShapeInfo().GetShape();
    if (bs.size()!=2 || bs[1]!=4 || ss.size()!=1 || ls.size()!=1 ||
        bs[0]!=ss[0] || ss[0]!=ls[0])
        throw std::runtime_error("Unexpected detection output shapes");
    const auto n=static_cast<std::size_t>(ss[0]);
    const float* boxes=out[0].GetTensorData<float>();
    const float* scores=out[1].GetTensorData<float>();
    const std::int64_t* labels=out[2].GetTensorData<std::int64_t>();
    std::vector<Detection> result;
    result.reserve(n);
    for(std::size_t i=0;i<n;++i) if(scores[i]>=confidence_threshold_)
        result.push_back({boxes[4*i],boxes[4*i+1],boxes[4*i+2],boxes[4*i+3],scores[i],labels[i]});
    return result;
}
}
