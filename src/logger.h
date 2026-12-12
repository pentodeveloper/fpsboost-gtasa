#pragma once
#include <windows.h>
#include <string>

class Logger {
public:
    void Initialize(const std::wstring& path, bool enabled);
    void Write(const wchar_t* message);
private:
    std::wstring path_;
    bool enabled_ = false;
    SRWLOCK lock_ = SRWLOCK_INIT;
};
