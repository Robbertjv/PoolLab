#pragma once

#include <stddef.h>
#include <stdint.h>

#include "poollab/PoolLabError.h"
#include "poollab/protocol/PoolLabProtocol.h"

namespace poollab
{

class DateTimeCommand
{
public:
    static constexpr size_t kGetTimezoneRequestLength = 1;
    static constexpr size_t kSetEpochTimeRequestLength = 9;
    static constexpr size_t kSetTimezoneMaxLength = 64;
    static constexpr size_t kSetTimezoneMaxRequestLength = 67;

    explicit DateTimeCommand(PoolLabProtocol &protocol);

    static void buildGetTimezoneRequest(
        uint8_t (&request)[kGetTimezoneRequestLength]
    );

    static void buildSetEpochTimeRequest(
        uint64_t epochSeconds,
        uint8_t (&request)[kSetEpochTimeRequestLength]
    );

    static PoolLabError buildSetTimezoneRequest(
        const char *timezone,
        uint8_t *request,
        size_t capacity,
        size_t &outLength
    );

    PoolLabError getTimezone(
        char *outTimezone,
        size_t outTimezoneSize
    );

    PoolLabError setEpochTime(uint64_t epochSeconds);
    PoolLabError setTimezone(const char *timezone);

private:
    static bool validateAsciiText(
        const char *text,
        size_t maxLength,
        size_t &outLength
    );

private:
    PoolLabProtocol &protocol_;
};

} // namespace poollab
