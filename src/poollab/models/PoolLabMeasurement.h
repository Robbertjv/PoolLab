#pragma once

#include <stddef.h>
#include <stdint.h>
#include <string.h>

namespace poollab
{

struct PoolLabMeasurement
{
    static constexpr size_t kRecordLength = 24;

    bool valid = false;

    uint8_t sourceId = 0;
    uint8_t status = 0;
    uint16_t parameterId = 0;

    // Bytes 4..7 are currently preserved because their meaning is not yet modeled.
    uint8_t reservedBytes4To7[4] = {0};

    uint64_t timestamp = 0;
    float value = 0.0f;

    // Bytes 20..23 are currently preserved because their meaning is not yet modeled.
    uint8_t reservedBytes20To23[4] = {0};

    uint8_t rawRecord[kRecordLength] = {0};
    size_t rawRecordLength = 0;

    void clear()
    {
        valid = false;
        sourceId = 0;
        status = 0;
        parameterId = 0;
        memset(reservedBytes4To7, 0, sizeof(reservedBytes4To7));
        timestamp = 0;
        value = 0.0f;
        memset(reservedBytes20To23, 0, sizeof(reservedBytes20To23));
        memset(rawRecord, 0, sizeof(rawRecord));
        rawRecordLength = 0;
    }
};

} // namespace poollab
