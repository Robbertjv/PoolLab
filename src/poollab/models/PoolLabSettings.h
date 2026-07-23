#pragma once

#include <stddef.h>
#include <stdint.h>
#include <string.h>

namespace poollab
{

struct PoolLabSettings
{
    static constexpr size_t kWifiSsidBufferLength = 33;
    static constexpr size_t kCloudAccountBufferLength = 65;
    static constexpr size_t kApiPathBufferLength = 129;

    bool valid = false;

    // Configuration values observed in Quick Info and related commands.
    uint8_t backlightLevel = 0;
    uint8_t liquidMeasurementMode = 0;

    uint8_t selectedT1 = 0;
    uint8_t selectedT2 = 0;
    uint8_t selectedT3 = 0;

    uint8_t timeFormat = 0;
    uint8_t dateFormat = 0;

    // Timezone command exists in the protocol, but until its exact parser
    // is finalized this is kept as a raw protocol-level value.
    int32_t timezoneRaw = 0;

    uint16_t autoDimmingSeconds = 0;
    uint16_t autoOffSeconds = 0;

    // Connectivity-related configuration.
    char wifiSsid[kWifiSsidBufferLength] = {0};
    char cloudAccount[kCloudAccountBufferLength] = {0};

    // API path commands are documented in the protocol, so the settings model
    // reserves space for them even if their command parsers are added later.
    char updateApiPath[kApiPathBufferLength] = {0};
    char cloudApiPath[kApiPathBufferLength] = {0};

    void clear()
    {
        valid = false;

        backlightLevel = 0;
        liquidMeasurementMode = 0;

        selectedT1 = 0;
        selectedT2 = 0;
        selectedT3 = 0;

        timeFormat = 0;
        dateFormat = 0;

        timezoneRaw = 0;

        autoDimmingSeconds = 0;
        autoOffSeconds = 0;

        memset(wifiSsid, 0, sizeof(wifiSsid));
        memset(cloudAccount, 0, sizeof(cloudAccount));
        memset(updateApiPath, 0, sizeof(updateApiPath));
        memset(cloudApiPath, 0, sizeof(cloudApiPath));
    }
};

} // namespace poollab
