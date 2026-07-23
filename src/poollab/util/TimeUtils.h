#pragma once

#include <Arduino.h>
#include <stddef.h>
#include <stdint.h>
#include <time.h>

namespace poollab
{
namespace util
{

class TimeUtils
{
public:
    static String formatEpochUtc(uint64_t epochSeconds);

    static void printEpochUtc(
        Print &out,
        uint64_t epochSeconds
    );

    static String formatUint64(uint64_t value);

    static void printUint64(
        Print &out,
        uint64_t value
    );

private:
    static bool toUtcTm(
        uint64_t epochSeconds,
        struct tm &outTm
    );
};

} // namespace util
} // namespace poollab
