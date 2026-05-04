cmake_minimum_required(VERSION 3.14)
project(onnx_hello)

set(CMAKE_CXX_STANDARD 17)

set(ORT_ROOT $ENV{HOME}/Workspace/onnxruntime-linux-x64-1.25.1)

include_directories(${ORT_ROOT}/include)
link_directories(${ORT_ROOT}/lib)

add_executable(onnx_hello main.cpp)
target_link_libraries(onnx_hello onnxruntime)
