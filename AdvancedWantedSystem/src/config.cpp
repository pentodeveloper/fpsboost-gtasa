#include "config.h"
#include <Windows.h>
#include <string>
AwsConfig LoadConfig() {
    AwsConfig c;
    wchar_t path[MAX_PATH]{};
    GetModuleFileNameW(nullptr, path, MAX_PATH);
    std::wstring p(path);
    const auto slash = p.find_last_of(L"\\/");
    p.resize(slash == std::wstring::npos ? 0 : slash + 1);
    p += L"AdvancedWantedSystem.ini";
    c.enabled = GetPrivateProfileIntW(L"General", L"Enabled", 1, p.c_str()) != 0;
    c.fbiEnabled = GetPrivateProfileIntW(L"FBI", L"Enabled", 1, p.c_str()) != 0;
    c.fbiActivationLevel = GetPrivateProfileIntW(L"FBI", L"ActivationWantedLevel", 5, p.c_str());
    c.maxRanchers = GetPrivateProfileIntW(L"FBI", L"MaxRanchers", 3, p.c_str());
    c.maxInterceptors = GetPrivateProfileIntW(L"FBI", L"MaxInterceptors", 2, p.c_str());
    c.dispatchCooldownMs = GetPrivateProfileIntW(L"FBI", L"DispatchCooldownMs", 45000, p.c_str());
    c.updateIntervalMs = GetPrivateProfileIntW(L"General", L"UpdateIntervalMs", 250, p.c_str());
    c.spawnOutsideView = GetPrivateProfileIntW(L"FBI", L"SpawnOutsideView", 1, p.c_str()) != 0;
    c.debugLog = GetPrivateProfileIntW(L"General", L"DebugLog", 1, p.c_str()) != 0;
    if (c.fbiActivationLevel < 1 || c.fbiActivationLevel > 6) c.fbiActivationLevel = 5;
    if (c.updateIntervalMs < 50) c.updateIntervalMs = 50;
    return c;
}
