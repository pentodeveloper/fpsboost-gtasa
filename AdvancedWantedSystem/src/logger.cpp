#include "logger.h"
#include <Windows.h>
#include <fstream>
#include <mutex>
void Log(const std::string& message) {
    static std::mutex mutex;
    std::lock_guard<std::mutex> lock(mutex);
    wchar_t path[MAX_PATH]{};
    GetModuleFileNameW(nullptr, path, MAX_PATH);
    std::wstring p(path);
    const auto slash = p.find_last_of(L"\\/");
    p.resize(slash == std::wstring::npos ? 0 : slash + 1);
    p += L"AdvancedWantedSystem.log";
    std::ofstream out(p, std::ios::app);
    if (out) out << "[AWS] " << message << '\n';
}
