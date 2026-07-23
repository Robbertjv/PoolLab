#pragma once

#include <Arduino.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>

namespace poollab
{

struct PoolLabDiscoveredDevice
{
    String name;
    String address;
    int rssi = -127;
    bool valid = false;

    void clear()
    {
        name = "";
        address = "";
        rssi = -127;
        valid = false;
    }
};

struct PoolLabNotificationFrame
{
    static constexpr size_t kMaxLength = 20;

    uint8_t data[kMaxLength] = {0};
    size_t length = 0;
    uint32_t receivedAtMs = 0;
    bool valid = false;

    void clear()
    {
        memset(data, 0, sizeof(data));
        length = 0;
        receivedAtMs = 0;
        valid = false;
    }
};

struct PoolLabBLETransportConfig
{
    String targetDeviceName = "PoolLab2";
    uint32_t scanDurationMs = 5000;
    uint32_t connectTimeoutMs = 10000;
    uint32_t notificationTimeoutMs = 5000;
    uint32_t postNotificationEnableDelayMs = 200;
};

} // namespace poollab
