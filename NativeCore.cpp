#include "NativeCore.h"
#include "ModuleConfig.h"
#include <iostream>
#include <exception>
#include <mutex>

namespace {
    std::mutex g_stateMutex;
    bool g_initialized = false;
    std::string g_lastStatus = "Sin iniciar";

    void SetStatus(const std::string& status) {
        std::lock_guard<std::mutex> lock(g_stateMutex);
        g_lastStatus = status;
        std::cout << "[" << ModuleConfig::kModuleName << "] " << g_lastStatus << std::endl;
    }
}

namespace NativeCore {
    void Initialize(const std::string& tag) {
        g_initialized = true;
        std::string activeTag = tag.empty() ? ModuleConfig::kModuleName : tag;
        SetStatus("Inicializado (" + activeTag + " v" + ModuleConfig::kModuleVersion + " / " + ModuleConfig::kTargetPlatform + ")");
    }

    std::string RunSafeTask(const std::string& input) {
        try {
            if (!g_initialized) {
                SetStatus("Error: nucleo no inicializado");
                return GetLastStatus();
            }
            if (input.empty()) {
                SetStatus("Aviso: entrada vacia");
                return GetLastStatus();
            }
            SetStatus("OK: " + input);
            return GetLastStatus();
        } catch (const std::exception& e) {
            SetStatus(std::string("Error C++: ") + e.what());
            return GetLastStatus();
        } catch (...) {
            SetStatus("Error C++: excepcion desconocida");
            return GetLastStatus();
        }
    }

    std::string GetLastStatus() {
        std::lock_guard<std::mutex> lock(g_stateMutex);
        return g_lastStatus;
    }
}
