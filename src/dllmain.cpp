#include <windows.h>
#include <string>
#include "config.h"
#include "logger.h"
#include "worker_pool.h"

namespace {
HMODULE g_module = nullptr;
HANDLE g_stopEvent = nullptr;
Logger g_logger;
WorkerPool g_workers;

std::wstring ModuleDirectory() {
    wchar_t path[MAX_PATH]{};
    GetModuleFileNameW(g_module, path, MAX_PATH);
    std::wstring result(path);
    const auto slash = result.find_last_of(L"\\/");
    return slash == std::wstring::npos ? L"." : result.substr(0, slash);
}

DWORD WINAPI Initialize(void*) {
    const auto dir = ModuleDirectory();
    const auto ini = dir + L"\\PerformanceOverdrive.ini";
    const auto log = dir + L"\\PerformanceOverdrive.log";
    const Config config = LoadConfig(ini);
    g_logger.Initialize(log, config.logging);
    if (!g_workers.Start(config, &g_logger)) {
        g_logger.Write(L"Failed to initialize telemetry workers.");
    }
    // Keep the module resident; the ASI is expected to live until game exit.
    return 0;
}
}

BOOL APIENTRY DllMain(HMODULE module, DWORD reason, LPVOID) {
    if (reason == DLL_PROCESS_ATTACH) {
        g_module = module;
        DisableThreadLibraryCalls(module);
        HANDLE init = CreateThread(nullptr, 0, Initialize, nullptr, 0, nullptr);
        if (init) CloseHandle(init);
    } else if (reason == DLL_PROCESS_DETACH) {
        // Signal only: never wait for worker threads while the loader lock is held.
        g_workers.RequestStop();
    }
    return TRUE;
}
