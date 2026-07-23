#include <Arduino.h>

#include "PoolLab.h"
#include "poollab/util/TimeUtils.h"

using namespace poollab;

namespace
{

PoolLab pool;

void printQuickInfoSummary(const PoolLabQuickInfo &info)
{
    Serial.println("Device Information");
    Serial.print("  Serial Number       : ");
    Serial.println(info.serialNumber);
    Serial.print("  Firmware Version    : ");
    Serial.println(info.firmwareVersion);
    Serial.print("  Hardware Revision   : ");
    Serial.println(info.hardwareRevision);
    Serial.print("  OEM ID              : ");
    Serial.println(info.oemId);
    Serial.print("  Database Version    : ");
    Serial.println(info.databaseVersion);
    Serial.print("  Time Format         : ");
    Serial.println(info.timeFormat);
    Serial.print("  Date Format         : ");
    Serial.println(info.dateFormat);
    Serial.print("  Device Time (UTC)   : ");
    Serial.println(util::TimeUtils::formatEpochUtc(info.timestamp));
    Serial.print("  WiFi Valid          : ");
    Serial.println(info.wifiValid);
    Serial.print("  Cloud Valid         : ");
    Serial.println(info.cloudValid);
    Serial.print("  Measurement Count   : ");
    Serial.println(info.measurementCount);
    Serial.print("  Source Count        : ");
    Serial.println(info.sourceCount);
}

} // namespace

void setup()
{
    Serial.begin(115200);
    delay(1000);

    Serial.println();
    Serial.println("=== PoolLab DeviceInformation Example ===");

    PoolLabError error = pool.begin();
    if (error != PoolLabError::Ok)
    {
        Serial.println(toString(error));
        return;
    }

    error = pool.scan();
    if (error != PoolLabError::Ok)
    {
        Serial.println(toString(error));
        return;
    }

    error = pool.connect();
    if (error != PoolLabError::Ok)
    {
        Serial.println(toString(error));
        return;
    }

    PoolLabQuickInfo info;
    error = pool.getQuickInfo(info);
    Serial.print("getQuickInfo() -> ");
    Serial.println(toString(error));

    if (error == PoolLabError::Ok)
    {
        printQuickInfoSummary(info);
    }

    char timezone[97] = {0};
    error = pool.getTimezone(timezone, sizeof(timezone));
    Serial.print("getTimezone() -> ");
    Serial.println(toString(error));
    if (error == PoolLabError::Ok)
    {
        Serial.print("  Timezone            : ");
        Serial.println(timezone);
    }

    pool.disconnect();
}

void loop()
{
    delay(1000);
}
