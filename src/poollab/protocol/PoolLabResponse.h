#pragma once

#include <stddef.h>
#include <stdint.h>
#include <string.h>

namespace poollab
{

struct PoolLabMisoSignal
{
    static constexpr size_t kNotificationLength = 20;

    uint8_t responseType = 0;
    uint8_t status = 0;
    uint16_t payloadLength = 0;
    uint8_t rawNotification[kNotificationLength] = {0};
    size_t notificationLength = 0;
    bool valid = false;

    void clear()
    {
        responseType = 0;
        status = 0;
        payloadLength = 0;
        memset(rawNotification, 0, sizeof(rawNotification));
        notificationLength = 0;
        valid = false;
    }
};

struct PoolLabProtocolResponse
{
    static constexpr size_t kMaxPayloadLength = 512;

    PoolLabMisoSignal signal;
    uint8_t payload[kMaxPayloadLength] = {0};
    size_t payloadLength = 0;
    bool valid = false;

    void clear()
    {
        signal.clear();
        memset(payload, 0, sizeof(payload));
        payloadLength = 0;
        valid = false;
    }
};

} // namespace poollab
