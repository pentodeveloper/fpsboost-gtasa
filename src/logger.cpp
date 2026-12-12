#include "logger.h"
#include <fstream>

void Logger::Initialize(const std::wstring& path, bool enabled) {
    path_ = path;
    enabled_ = enabled;
    if (enabled_) Write(L"PerformanceOverdrive loaded; diagnostic mode active.");
}

void Logger::Write(const wchar_t* message) {
    if (!enabled_ || path_.empty()) return;
    AcquireSRWLockExclusive(&lock_);
    {
        std::wofstream out(path_, std::ios::app);
        if (out) {
            SYSTEMTIME now{};
            GetLocalTime(&now);
            out << L"[" << now.wYear << L"-" << now.wMonth << L"-" << now.wDay
                << L" " << now.wHour << L":" << now.wMinute << L":" << now.wSecond
                << L"] " << message << L"\n";
        }
    }
    ReleaseSRWLockExclusive(&lock_);
}
