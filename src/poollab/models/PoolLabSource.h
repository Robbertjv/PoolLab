#pragma once

#include <stddef.h>
#include <stdint.h>
#include <string.h>

namespace poollab
{

struct PoolLabSource
{
    static constexpr size_t kRecordLength = 60;
    static constexpr size_t kNameLength = 24;
    static constexpr size_t kNameBufferLength = kNameLength + 1;
    static constexpr size_t kUuidLength = 32;

    bool valid = false;

    char name[kNameBufferLength] = {0};
    uint8_t uuid[kUuidLength] = {0};
    uint32_t index = 0;

    uint8_t rawRecord[kRecordLength] = {0};
    size_t rawRecordLength = 0;

    void clear()
    {
        valid = false;
        memset(name, 0, sizeof(name));
        memset(uuid, 0, sizeof(uuid));
        index = 0;
        memset(rawRecord, 0, sizeof(rawRecord));
        rawRecordLength = 0;
    }
};

} // namespace poollab
