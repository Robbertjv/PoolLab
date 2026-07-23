#pragma once

#include <stddef.h>
#include <stdint.h>
#include <string.h>

#include "poollab/PoolLabError.h"

namespace poollab
{

class DateTimeParser
{
public:
    static constexpr size_t kEpochLength = 8;
    static constexpr size_t kMaxTimezoneLength = 96;

    static PoolLabError parseEpoch64(
        const uint8_t *payload,
        size_t length,
        uint64_t &outEpochSeconds
    )
    {
        outEpochSeconds = 0;

        if (payload == nullptr)
        {
            return PoolLabError::ParseError;
        }

        if (length != kEpochLength)
        {
            return PoolLabError::InvalidLength;
        }

        uint64_t value = 0;

        for (size_t i = 0; i < kEpochLength; ++i)
        {
            value |=
                (static_cast<uint64_t>(payload[i]) << (8U * i));
        }

        outEpochSeconds = value;
        return PoolLabError::Ok;
    }

    static PoolLabError parseTimezoneString(
        const uint8_t *payload,
        size_t length,
        char *outTimezone,
        size_t outTimezoneSize
    )
    {
        if (outTimezone == nullptr || outTimezoneSize == 0)
        {
            return PoolLabError::ParseError;
        }

        clearBuffer(outTimezone, outTimezoneSize);

        if (payload == nullptr)
        {
            return PoolLabError::ParseError;
        }

        if (length == 0 || length > kMaxTimezoneLength)
        {
            return PoolLabError::InvalidLength;
        }

        copyAsciiField(
            outTimezone,
            outTimezoneSize,
            payload,
            length
        );

        return PoolLabError::Ok;
    }

private:
    static void clearBuffer(
        char *buffer,
        size_t bufferSize
    )
    {
        if (buffer == nullptr || bufferSize == 0)
        {
            return;
        }

        memset(buffer, 0, bufferSize);
    }

    static void copyAsciiField(
        char *destination,
        size_t destinationSize,
        const uint8_t *source,
        size_t sourceLength
    )
    {
        if (destination == nullptr || destinationSize == 0 || source == nullptr)
        {
            return;
        }

        memset(destination, 0, destinationSize);

        const size_t copyLength =
            (sourceLength < (destinationSize - 1))
                ? sourceLength
                : (destinationSize - 1);

        size_t writeIndex = 0;

        for (size_t i = 0; i < copyLength; ++i)
        {
            const uint8_t value = source[i];

            if (value == 0x00)
            {
                break;
            }

            destination[writeIndex++] =
                (value >= 32 && value <= 126)
                    ? static_cast<char>(value)
                    : '?';
        }

        destination[writeIndex] = '\0';
    }
};

} // namespace poollab
