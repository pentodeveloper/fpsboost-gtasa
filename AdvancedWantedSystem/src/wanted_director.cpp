#include "wanted_director.h"
#include "plugin.h"
#include "common.h"
#include "CTimer.h"
void WantedDirector::Update(const AwsConfig& config) {
    const unsigned int now = CTimer::m_snTimeInMilliseconds;
    if (static_cast<unsigned int>(now - m_lastUpdate) < config.updateIntervalMs) return;
    m_lastUpdate = now;
    auto* player = FindPlayerPed(0);
    if (!player || !player->GetWanted()) return;
    m_fbi.Update(player->GetWanted()->m_nWantedLevel, now, config);
}
