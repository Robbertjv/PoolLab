#pragma once

#include <stddef.h>
#include <stdint.h>

#include "poollab/PoolLabError.h"
#include "poollab/protocol/PoolLabProtocol.h"

namespace poollab
{

class BatteryCommand
{
public:
    static constexpr size_t kRequestLength = 1;
    static constexpr size_t kExpectedPayloadLength = 6;

    explicit BatteryCommand(PoolLabProtocol &protocol);

    static void buildRequest(uint8_t (&request)[kRequestLength]);

    PoolLabError execute(uint32_t &outBatteryMillivolts);

private:
    static uint32_t readUInt32LE(const uint8_t *data);

private:
    PoolLabProtocol &protocol_;
};

} // namespace poollab
