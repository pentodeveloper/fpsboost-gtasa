#include "worker_pool.h"
#include <psapi.h>

WorkerPool::~WorkerPool() {
    RequestStop();
    Join();
    if (stopEvent_) CloseHandle(stopEvent_);
}

bool WorkerPool::Start(const Config& config, Logger* logger) {
    if (started_.exchange(true)) return true;
    logger_ = logger;
    sampleIntervalMs_ = config.sampleIntervalMs;

    SYSTEM_INFO si{};
    GetSystemInfo(&si);
    count_ = config.workerCount;
    if (count_ == 0) count_ = si.dwNumberOfProcessors > 1 ? si.dwNumberOfProcessors - 1 : 1;
    if (count_ > threads_.size()) count_ = static_cast<unsigned>(threads_.size());
    if (count_ == 0) count_ = 1;

    stopEvent_ = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (!stopEvent_) { started_ = false; return false; }

    for (unsigned i = 0; i < count_; ++i) {
        contexts_[i] = { this, i };
        threads_[i] = CreateThread(nullptr, 0, ThreadProc, &contexts_[i], 0, nullptr);
        if (!threads_[i]) {
            RequestStop();
            Join();
            started_ = false;
            return false;
        }
        SetThreadPriority(threads_[i], THREAD_PRIORITY_BELOW_NORMAL);
    }
    if (logger_) logger_->Write(L"Background telemetry workers started.");
    return true;
}

void WorkerPool::RequestStop() {
    if (stopEvent_) SetEvent(stopEvent_);
}

void WorkerPool::Join() {
    for (unsigned i = 0; i < count_; ++i) {
        if (threads_[i]) {
            WaitForSingleObject(threads_[i], 5000);
            CloseHandle(threads_[i]);
            threads_[i] = nullptr;
        }
    }
    count_ = 0;
}

DWORD WINAPI WorkerPool::ThreadProc(void* parameter) {
    const auto* ctx = static_cast<ThreadContext*>(parameter);
    return ctx->owner->Run(ctx->index);
}

DWORD WorkerPool::Run(unsigned index) {
    unsigned cycles = 0;
    while (WaitForSingleObject(stopEvent_, sampleIntervalMs_) == WAIT_TIMEOUT) {
        // Independent Windows telemetry only. No GTA engine/game memory access.
        if (index == 0) SampleMemory();
        if (index == 1) SampleProcess();

        if (index == 0 && (++cycles % 30 == 0) && logger_) {
            MEMORYSTATUSEX mem{};
            mem.dwLength = sizeof(mem);
            if (GlobalMemoryStatusEx(&mem)) {
                wchar_t line[160]{};
                swprintf_s(line, L"RAM available: %llu MB / %llu MB",
                    telemetry_.availablePhysicalMb.load(),
                    telemetry_.totalPhysicalMb.load());
                logger_->Write(line);
            }
        }
    }
    return 0;
}

void WorkerPool::SampleMemory() {
    MEMORYSTATUSEX mem{};
    mem.dwLength = sizeof(mem);
    if (GlobalMemoryStatusEx(&mem)) {
        telemetry_.availablePhysicalMb = mem.ullAvailPhys / (1024ull * 1024ull);
        telemetry_.totalPhysicalMb = mem.ullTotalPhys / (1024ull * 1024ull);
    }

    FILETIME idle{}, kernel{}, user{};
    if (GetSystemTimes(&idle, &kernel, &user)) {
        ULARGE_INTEGER k{}, u{};
        k.LowPart = kernel.dwLowDateTime; k.HighPart = kernel.dwHighDateTime;
        u.LowPart = user.dwLowDateTime; u.HighPart = user.dwHighDateTime;
        telemetry_.cpuKernel100ns = k.QuadPart;
        telemetry_.cpuUser100ns = u.QuadPart;
    }
}

void WorkerPool::SampleProcess() {
    PROCESS_MEMORY_COUNTERS_EX pmc{};
    pmc.cb = sizeof(pmc);
    if (GetProcessMemoryInfo(GetCurrentProcess(),
        reinterpret_cast<PROCESS_MEMORY_COUNTERS*>(&pmc), sizeof(pmc))) {
        telemetry_.processWorkingSetMb = pmc.WorkingSetSize / (1024ull * 1024ull);
    }
}
