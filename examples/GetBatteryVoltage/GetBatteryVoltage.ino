#include <Arduino.h>

#include "PoolLab.h"

using namespace poollab;

namespace
{

PoolLab pool;

} // namespace

void setup()
{
    Serial.begin(115200);
    delay(1000);

    Serial.println();
    Serial.println("=== PoolLab BatteryVoltage Example ===");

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

    uint32_t batteryMillivolts = 0;
    error = pool.getBatteryVoltage(batteryMillivolts);

    Serial.print("getBatteryVoltage() -> ");
    Serial.println(toString(error));

    if (error == PoolLabError::Ok)
    {
        Serial.print("Battery Voltage: ");
        Serial.print(batteryMillivolts);
        Serial.println(" mV");

        if (batteryMillivolts < 3700)
        {
            Serial.println("Warning: battery below recommended connection threshold (3700 mV).");
        }
        else if (batteryMillivolts < 3850)
        {
            Serial.println("Warning: battery low for firmware/database update operations (< 3850 mV).");
        }
        else
        {
            Serial.println("Battery level OK.");
        }
    }

    delay(500);
    pool.disconnect();
}

void loop()
{
    delay(1000);
}
