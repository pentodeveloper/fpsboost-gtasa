#pragma once
#include <windows.h>
#include <atomic>
#include <array>
#include "config.h"
#include "logger.h"

struct Telemetry {
    std::atomic<unsigned long long> availablePhysicalMb{0};
    std::atomic<unsigned long long> totalPhysicalMb{0};
    std::atomic<unsigned long long> processWorkingSetMb{0};
    std::atomic<unsigned long long> cpuKernel100ns{0};
    std::atomic<unsigned long long> cpuUser100ns{0};
};

class WorkerPool {
public:
    bool Start(const Config& config, Logger* logger);
    void RequestStop();
    void Join();
    ~WorkerPool();

private:
    struct ThreadContext { WorkerPool* owner; unsigned index; };
    static DWORD WINAPI ThreadProc(void* parameter);
    DWORD Run(unsigned index);
    void SampleMemory();
    void SampleProcess();

    std::array<HANDLE, 4> threads_{};
    std::array<ThreadContext, 4> contexts_{};
    unsigned count_ = 0;
    HANDLE stopEvent_ = nullptr;
    DWORD sampleIntervalMs_ = 1000;
    std::atomic<bool> started_{false};
    Logger* logger_ = nullptr;
    Telemetry telemetry_;
};
