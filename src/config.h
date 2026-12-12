#pragma once
#include <windows.h>
#include <string>

struct Config {
    unsigned workerCount = 0; // 0 = automatic, capped at 4
    unsigned sampleIntervalMs = 1000;
    bool logging = true;
};

Config LoadConfig(const std::wstring& iniPath);
