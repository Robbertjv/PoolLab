#pragma once

#include <stddef.h>
#include <stdint.h>
#include <string.h>

#include "poollab/PoolLabError.h"

namespace poollab
{

struct PoolLabStatus
{
    static constexpr size_t kDeviceNameBufferLength = 32;
    static constexpr size_t kDeviceAddressBufferLength = 18;

    // Library/runtime state.
    bool initialized = false;
    bool deviceDiscovered = false;
    bool connected = false;
    bool notificationsEnabled = false;

    // Indicates whether a trustworthy Quick Info snapshot has been read.
    bool quickInfoAvailable = false;

    // Discovery/connection context.
    char deviceName[kDeviceNameBufferLength] = {0};
    char deviceAddress[kDeviceAddressBufferLength] = {0};
    int32_t rssi = -127;

    // Last protocol transaction result.
    PoolLabError lastError = PoolLabError::Ok;
    uint8_t lastResponseType = 0;
    uint8_t lastStatusCode = 0;
    uint16_t lastPayloadLength = 0;

    // Device state information typically learned from Quick Info and related commands.
    uint8_t wifiValid = 0;
    uint8_t cloudValid = 0;

    uint16_t measurementCount = 0;
    uint16_t sourceCount = 0;
    uint64_t deviceTimestamp = 0;

    // Optional future status fields.
    bool batteryVoltageAvailable = false;
    uint16_t batteryMillivolts = 0;

    void clear()
    {
        initialized = false;
        deviceDiscovered = false;
        connected = false;
        notificationsEnabled = false;
        quickInfoAvailable = false;

        memset(deviceName, 0, sizeof(deviceName));
        memset(deviceAddress, 0, sizeof(deviceAddress));
        rssi = -127;

        lastError = PoolLabError::Ok;
        lastResponseType = 0;
        lastStatusCode = 0;
        lastPayloadLength = 0;

        wifiValid = 0;
        cloudValid = 0;

        measurementCount = 0;
        sourceCount = 0;
        deviceTimestamp = 0;

        batteryVoltageAvailable = false;
        batteryMillivolts = 0;
    }
};

} // namespace poollab
