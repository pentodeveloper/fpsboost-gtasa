#pragma once
struct AwsConfig {
    bool enabled = true;
    bool fbiEnabled = true;
    unsigned int fbiActivationLevel = 5;
    unsigned int maxRanchers = 3;
    unsigned int maxInterceptors = 2;
    unsigned int dispatchCooldownMs = 45000;
    unsigned int updateIntervalMs = 250;
    bool spawnOutsideView = true;
    bool debugLog = true;
};
AwsConfig LoadConfig();
