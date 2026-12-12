#pragma once
#include "config.h"
class FbiInterceptors {
public:
    void Update(unsigned int wantedLevel, unsigned int nowMs, const AwsConfig& config);
    void Reset();
private:
    bool m_active = false;
    unsigned int m_lastDispatch = 0;
};
