#include "config.h"

Config LoadConfig(const std::wstring& iniPath) {
    Config cfg;
    cfg.workerCount = GetPrivateProfileIntW(L"General", L"WorkerCount", 0, iniPath.c_str());
    cfg.sampleIntervalMs = GetPrivateProfileIntW(L"Telemetry", L"SampleIntervalMs", 1000, iniPath.c_str());
    cfg.logging = GetPrivateProfileIntW(L"General", L"Logging", 1, iniPath.c_str()) != 0;

    if (cfg.workerCount > 4) cfg.workerCount = 4;
    if (cfg.sampleIntervalMs < 500) cfg.sampleIntervalMs = 500;
    if (cfg.sampleIntervalMs > 10000) cfg.sampleIntervalMs = 10000;
    return cfg;
}
