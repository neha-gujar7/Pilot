
cmake_minimum_required(VERSION 3.18)
project(edgepilot_module7 LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(NOT DEFINED ONNXRUNTIME_ROOT)
  message(FATAL_ERROR "Pass -DONNXRUNTIME_ROOT=/path/to/onnxruntime")
endif()

find_package(OpenCV REQUIRED COMPONENTS core imgproc videoio)

add_executable(edgepilot_runtime
  src/runtime_integration.cpp
  ../src/monitoring/resource_monitor.cpp
  ../module5/src/scheduler/adaptive_scheduler.cpp
  ../module6/src/runtime/inference_engine.cpp
)
target_include_directories(edgepilot_runtime PRIVATE
  ../include
  ../module5/include
  ../module6/include
  ${ONNXRUNTIME_ROOT}/include
  ${OpenCV_INCLUDE_DIRS}
)
target_link_directories(edgepilot_runtime PRIVATE ${ONNXRUNTIME_ROOT}/lib)
target_link_libraries(edgepilot_runtime PRIVATE onnxruntime ${OpenCV_LIBS})
set_target_properties(edgepilot_runtime PROPERTIES
  BUILD_RPATH "${ONNXRUNTIME_ROOT}/lib"
)
