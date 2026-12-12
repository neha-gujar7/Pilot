#include "runtime/inference_engine.h"
#include "video/preprocessor.h"
#include <opencv2/imgcodecs.hpp>
#include <algorithm>
#include <exception>
#include <iostream>
int main(int argc,char* argv[]) {
    if(argc<3){std::cerr<<"Usage: inference_demo <model.onnx> <image>\\n";return 2;}
    try {
        cv::Mat image=cv::imread(argv[2],cv::IMREAD_COLOR);
        if(image.empty()){std::cerr<<"Could not read image\\n";return 3;}
        edgepilot::video::Preprocessor prep(320,320);
        auto frame=prep.process(image);
        edgepilot::runtime::InferenceConfig cfg;
        cfg.intra_op_threads=2; cfg.confidence_threshold=0.25f;
        edgepilot::runtime::InferenceEngine engine(argv[1],cfg);
        auto detections=engine.infer(frame.data);
        std::cout<<"EdgePilot C++ inference completed.\\n"
                 <<"Image: "<<image.cols<<"x"<<image.rows<<"\\n"
                 <<"Detections >= 0.25: "<<detections.size()<<"\\n";
        for(std::size_t i=0;i<std::min<std::size_t>(10,detections.size());++i){
            const auto& d=detections[i];
            std::cout<<"class="<<d.class_id<<" score="<<d.score
                     <<" box=["<<d.x1<<","<<d.y1<<","<<d.x2<<","<<d.y2<<"]\\n";
        }
        return 0;
    } catch(const std::exception& e){std::cerr<<"Inference failed: "<<e.what()<<"\\n";return 1;}
}
