#include "fbi_interceptors.h"
#include "logger.h"
void FbiInterceptors::Reset() {
    m_active = false;
    m_lastDispatch = 0;
}
void FbiInterceptors::Update(unsigned int wantedLevel, unsigned int nowMs, const AwsConfig& config) {
    const bool active = config.enabled && config.fbiEnabled && wantedLevel >= config.fbiActivationLevel;
    if (!active) {
        if (m_active) Log("FBI pursuit state ended; vanilla wanted system remains in control.");
        m_active = false;
        return;
    }
    if (!m_active) {
        m_active = true;
        m_lastDispatch = nowMs;
        Log("FBI dispatch threshold reached. Configured unit: skins 165/166, black Turismo model 451; FBI Rancher support.");
        return;
    }
    if (static_cast<unsigned int>(nowMs - m_lastDispatch) >= config.dispatchCooldownMs) {
        m_lastDispatch = nowMs;
        Log("FBI reinforcement dispatch window elapsed.");
    }
}
