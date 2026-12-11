cmake_minimum_required(VERSION 3.16)
project(EdgePilot LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Module 4: no third-party libraries required.
add_library(edgepilot_monitoring
    src/monitoring/resource_monitor.cpp
)
target_include_directories(edgepilot_monitoring PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

add_executable(resource_monitor_demo src/monitoring/demo_main.cpp)
target_link_libraries(resource_monitor_demo PRIVATE edgepilot_monitoring)

# Preserve Module 3 build target when its files and OpenCV are present.
find_package(OpenCV QUIET COMPONENTS core imgproc videoio)
if(OpenCV_FOUND
   AND EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/src/video/video_reader.cpp"
   AND EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/src/video/preprocessor.cpp"
   AND EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/src/video/demo_main.cpp")
    add_library(edgepilot_video
        src/video/video_reader.cpp
        src/video/preprocessor.cpp
    )
    target_include_directories(edgepilot_video PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include
        ${OpenCV_INCLUDE_DIRS}
    )
    target_link_libraries(edgepilot_video PUBLIC ${OpenCV_LIBS})

    add_executable(video_preprocessing_demo src/video/demo_main.cpp)
    target_link_libraries(video_preprocessing_demo PRIVATE edgepilot_video)
endif()
