#include "poollab/commands/BatteryCommand.h"

#include "poollab/protocol/PoolLabCommandDef.h"
#include "poollab/protocol/PoolLabResponse.h"

namespace poollab
{

BatteryCommand::BatteryCommand(PoolLabProtocol &protocol) :
    protocol_(protocol)
{
}

void BatteryCommand::buildRequest(uint8_t (&request)[kRequestLength])
{
    request[0] = command_definitions::GetBatteryVoltage.commandId;
}

PoolLabError BatteryCommand::execute(uint32_t &outBatteryMillivolts)
{
    outBatteryMillivolts = 0;

    uint8_t request[kRequestLength] = {0};
    buildRequest(request);

    PoolLabProtocolResponse response;

    PoolLabError error = protocol_.execute(
        command_definitions::GetBatteryVoltage,
        request,
        sizeof(request),
        response,
        kExpectedPayloadLength
    );

    if (error != PoolLabError::Ok)
    {
        return error;
    }

    if (response.payloadLength != kExpectedPayloadLength)
    {
        return PoolLabError::InvalidLength;
    }

    if (response.payload[4] != 0x00 || response.payload[5] != 0x00)
    {
        return PoolLabError::InvalidResponse;
    }

    outBatteryMillivolts = readUInt32LE(response.payload);
    return PoolLabError::Ok;
}

uint32_t BatteryCommand::readUInt32LE(const uint8_t *data)
{
    return static_cast<uint32_t>(data[0]) |
           (static_cast<uint32_t>(data[1]) << 8) |
           (static_cast<uint32_t>(data[2]) << 16) |
           (static_cast<uint32_t>(data[3]) << 24);
}

} // namespace poollab
