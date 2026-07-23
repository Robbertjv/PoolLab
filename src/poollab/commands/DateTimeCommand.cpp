#include "poollab/commands/DateTimeCommand.h"

#include <string.h>

#include "poollab/parsers/DateTimeParser.h"
#include "poollab/protocol/PoolLabCommandDef.h"
#include "poollab/protocol/PoolLabResponse.h"

namespace poollab
{

DateTimeCommand::DateTimeCommand(PoolLabProtocol &protocol) :
    protocol_(protocol)
{
}

void DateTimeCommand::buildGetTimezoneRequest(
    uint8_t (&request)[kGetTimezoneRequestLength]
)
{
    request[0] = command_definitions::GetTimezone.commandId;
}

void DateTimeCommand::buildSetEpochTimeRequest(
    uint64_t epochSeconds,
    uint8_t (&request)[kSetEpochTimeRequestLength]
)
{
    request[0] = command_definitions::SetEpochTime.commandId;

    for (size_t i = 0; i < 8; ++i)
    {
        request[1 + i] =
            static_cast<uint8_t>((epochSeconds >> (8U * i)) & 0xFFU);
    }
}

PoolLabError DateTimeCommand::buildSetTimezoneRequest(
    const char *timezone,
    uint8_t *request,
    size_t capacity,
    size_t &outLength
)
{
    outLength = 0;

    if (request == nullptr)
    {
        return PoolLabError::InvalidArgument;
    }

    size_t timezoneLength = 0;
    if (!validateAsciiText(timezone, kSetTimezoneMaxLength, timezoneLength))
    {
        return PoolLabError::InvalidArgument;
    }

    const size_t requiredLength = 1 + 2 + timezoneLength;
    if (capacity < requiredLength)
    {
        return PoolLabError::InvalidLength;
    }

    memset(request, 0, capacity);

    request[0] = command_definitions::SetTimezone.commandId;
    request[1] = static_cast<uint8_t>(timezoneLength & 0xFFU);
    request[2] = static_cast<uint8_t>((timezoneLength >> 8U) & 0xFFU);

    if (timezoneLength > 0)
    {
        memcpy(request + 3, timezone, timezoneLength);
    }

    outLength = requiredLength;
    return PoolLabError::Ok;
}

PoolLabError DateTimeCommand::getTimezone(
    char *outTimezone,
    size_t outTimezoneSize
)
{
    if (outTimezone == nullptr || outTimezoneSize == 0)
    {
        return PoolLabError::InvalidArgument;
    }

    outTimezone[0] = '\0';

    uint8_t request[kGetTimezoneRequestLength] = {0};
    buildGetTimezoneRequest(request);

    PoolLabProtocolResponse response;
    const PoolLabError error = protocol_.execute(
        command_definitions::GetTimezone,
        request,
        sizeof(request),
        response
    );

    if (error != PoolLabError::Ok)
    {
        return error;
    }

    return DateTimeParser::parseTimezoneString(
        response.payload,
        response.payloadLength,
        outTimezone,
        outTimezoneSize
    );
}

PoolLabError DateTimeCommand::setEpochTime(uint64_t epochSeconds)
{
    uint8_t request[kSetEpochTimeRequestLength] = {0};
    buildSetEpochTimeRequest(epochSeconds, request);

    PoolLabProtocolResponse response;
    return protocol_.execute(
        command_definitions::SetEpochTime,
        request,
        sizeof(request),
        response,
        0
    );
}

PoolLabError DateTimeCommand::setTimezone(const char *timezone)
{
    uint8_t request[kSetTimezoneMaxRequestLength] = {0};
    size_t requestLength = 0;

    PoolLabError error = buildSetTimezoneRequest(
        timezone,
        request,
        sizeof(request),
        requestLength
    );

    if (error != PoolLabError::Ok)
    {
        return error;
    }

    PoolLabProtocolResponse response;
    return protocol_.execute(
        command_definitions::SetTimezone,
        request,
        requestLength,
        response,
        0
    );
}

bool DateTimeCommand::validateAsciiText(
    const char *text,
    size_t maxLength,
    size_t &outLength
)
{
    outLength = 0;

    if (text == nullptr)
    {
        return false;
    }

    while (text[outLength] != '\0')
    {
        const uint8_t value = static_cast<uint8_t>(text[outLength]);

        if (outLength >= maxLength)
        {
            return false;
        }

        if (value < 32U || value > 126U)
        {
            return false;
        }

        ++outLength;
    }

    return outLength > 0;
}

} // namespace poollab
