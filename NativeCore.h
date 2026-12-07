#pragma once
#include <string>

namespace NativeCore {
    void Initialize(const std::string& tag);
    std::string RunSafeTask(const std::string& input);
    std::string GetLastStatus();
}
