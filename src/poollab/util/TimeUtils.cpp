#include "poollab/util/TimeUtils.h"

#include <limits.h>

namespace poollab
{
namespace util
{

String TimeUtils::formatEpochUtc(uint64_t epochSeconds)
{
    struct tm utcTime;

    if (!toUtcTm(epochSeconds, utcTime))
    {
        return String("INVALID_TIME");
    }

    char buffer[32] = {0};

    const size_t written = strftime(
        buffer,
        sizeof(buffer),
        "%Y-%m-%dT%H:%M:%SZ",
        &utcTime
    );

    if (written == 0)
    {
        return String("INVALID_TIME");
    }

    return String(buffer);
}

void TimeUtils::printEpochUtc(
    Print &out,
    uint64_t epochSeconds
)
{
    out.print(formatEpochUtc(epochSeconds));
}

String TimeUtils::formatUint64(uint64_t value)
{
    char buffer[21] = {0};

    if (value == 0)
    {
        return String("0");
    }

    size_t index = sizeof(buffer) - 1;
    buffer[index] = '\0';

    while (value > 0 && index > 0)
    {
        --index;
        buffer[index] = static_cast<char>('0' + (value % 10ULL));
        value /= 10ULL;
    }

    return String(&buffer[index]);
}

void TimeUtils::printUint64(
    Print &out,
    uint64_t value
)
{
    out.print(formatUint64(value));
}

bool TimeUtils::toUtcTm(
    uint64_t epochSeconds,
    struct tm &outTm
)
{
    // Defensive guard for platforms where time_t may be narrower than uint64_t.
    if (sizeof(time_t) < sizeof(uint64_t))
    {
        const uint64_t maxTimeT =
            static_cast<uint64_t>(LONG_MAX);

        if (epochSeconds > maxTimeT)
        {
            return false;
        }
    }

    const time_t rawTime =
        static_cast<time_t>(epochSeconds);

    return gmtime_r(&rawTime, &outTm) != nullptr;
}

} // namespace util
} // namespace poollab
