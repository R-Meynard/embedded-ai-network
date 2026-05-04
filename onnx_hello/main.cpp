#include <iostream>
#include "onnxruntime_cxx_api.h"

int main() {
    Ort::Env env(ORT_LOGGING_LEVEL_WARNING, "hello_ort");
    std::cout << "ONNX Runtime version : "
              << OrtGetApiBase()->GetVersionString()
              << std::endl;
    std::cout << "Environnement ONNX Runtime initialise avec succes." << std::endl;
    return 0;
}
