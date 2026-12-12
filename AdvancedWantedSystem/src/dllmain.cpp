#include <Windows.h>
#include "plugin.h"
#include "config.h"
#include "logger.h"
#include "wanted_director.h"
namespace {
AwsConfig g_config;
WantedDirector g_director;
class AdvancedWantedSystemPlugin {
public:
    AdvancedWantedSystemPlugin() {
        g_config = LoadConfig();
        Log("Advanced Wanted System loaded; Plugin-SDK game-process integration active.");
        plugin::Events::gameProcessEvent += [] {
            if (g_config.enabled) g_director.Update(g_config);
        };
    }
};
AdvancedWantedSystemPlugin g_plugin;
}
BOOL APIENTRY DllMain(HMODULE module, DWORD reason, LPVOID) {
    if (reason == DLL_PROCESS_ATTACH) DisableThreadLibraryCalls(module);
    return TRUE;
}
