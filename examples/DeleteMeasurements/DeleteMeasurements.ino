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
    Serial.println("=== PoolLab DeleteMeasurements Example ===");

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

    error = pool.clearMeasurements();
    Serial.print("clearMeasurements() -> ");
    Serial.println(toString(error));

    pool.disconnect();
}

void loop()
{
    delay(1000);
}
