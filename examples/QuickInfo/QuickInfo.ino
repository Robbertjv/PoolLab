#include <Arduino.h>

#include "PoolLab.h"
#include "poollab/util/HexDump.h"
#include "poollab/util/TimeUtils.h"

using namespace poollab;

namespace
{

PoolLab pool;

void printQuickInfo(const PoolLabQuickInfo &info)
{
    Serial.println("Quick Info");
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
    Serial.print("  Measurement Count   : ");
    Serial.println(info.measurementCount);
    Serial.print("  Source Count        : ");
    Serial.println(info.sourceCount);
    Serial.print("  WiFi Valid          : ");
    Serial.println(info.wifiValid);
    Serial.print("  Cloud Valid         : ");
    Serial.println(info.cloudValid);
    Serial.print("  Cloud Account       : ");
    Serial.println(info.cloudAccount);
    Serial.print("  Device Time (UTC)   : ");
    Serial.println(util::TimeUtils::formatEpochUtc(info.timestamp));

#if defined(POOLLAB_PROTOCOL_TRACE)
    Serial.println();
    Serial.println("Raw Quick Info Payload:");
    util::HexDump::print(Serial, info.rawPayload, info.rawPayloadLength);
#endif
}

} // namespace

void setup()
{
    Serial.begin(115200);
    delay(1000);

    Serial.println();
    Serial.println("=== PoolLab QuickInfo Example ===");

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
        printQuickInfo(info);
    }

    pool.disconnect();
}

void loop()
{
    delay(1000);
}
