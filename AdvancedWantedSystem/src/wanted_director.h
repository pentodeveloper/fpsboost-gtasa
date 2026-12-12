#pragma once
#include "config.h"
#include "fbi_interceptors.h"
class WantedDirector {
public:
    void Update(const AwsConfig& config);
private:
    unsigned int m_lastUpdate = 0;
    FbiInterceptors m_fbi;
};
