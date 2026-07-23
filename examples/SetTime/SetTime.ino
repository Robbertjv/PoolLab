#include <Arduino.h>

#include "PoolLab.h"
#include "poollab/util/TimeUtils.h"

using namespace poollab;

namespace
{

PoolLab pool;

// Set this to the desired UTC Unix epoch time.
// Example: 2026-07-23 12:00:00 UTC
constexpr uint64_t kTargetEpochTime = 1784808000ULL;

// Optional: set a timezone string after setting the epoch time.
// Leave commented out if you only want to set UTC time.
// const char *kTargetTimezone = "Europe/Amsterdam";

} // namespace

void setup()
{
    Serial.begin(115200);
    delay(1000);

    Serial.println();
    Serial.println("=== PoolLab SetTime Example ===");

    PoolLabError error = pool.begin();
    if (error != PoolLabError::Ok)
    {
        Serial.print("begin() -> ");
        Serial.println(toString(error));
        return;
    }

    error = pool.scan();
    if (error != PoolLabError::Ok)
    {
        Serial.print("scan() -> ");
        Serial.println(toString(error));
        return;
    }

    error = pool.connect();
    if (error != PoolLabError::Ok)
    {
        Serial.print("connect() -> ");
        Serial.println(toString(error));
        return;
    }

    Serial.print("Setting device time to UTC epoch: ");
    Serial.println(util::TimeUtils::formatUint64(kTargetEpochTime));
    Serial.print("Target UTC time: ");
    Serial.println(util::TimeUtils::formatEpochUtc(kTargetEpochTime));

    error = pool.setEpochTime(kTargetEpochTime);
    Serial.print("setEpochTime() -> ");
    Serial.println(toString(error));

    /*
    if (error == PoolLabError::Ok)
    {
        error = pool.setTimezone(kTargetTimezone);
        Serial.print("setTimezone() -> ");
        Serial.println(toString(error));
    }
    */

    if (error == PoolLabError::Ok)
    {
        PoolLabQuickInfo info;
        error = pool.getQuickInfo(info);
        Serial.print("getQuickInfo() -> ");
        Serial.println(toString(error));

        if (error == PoolLabError::Ok)
        {
            Serial.print("Device Time (UTC)   : ");
            Serial.println(util::TimeUtils::formatEpochUtc(info.timestamp));
        }
    }

    pool.disconnect();
}

void loop()
{
    delay(1000);
}
