#include <Arduino.h>

#include "PoolLab.h"
#include "poollab/util/TimeUtils.h"

using namespace poollab;

namespace
{

PoolLab pool;

struct DownloadContext
{
    size_t receivedCount = 0;
};

bool onMeasurement(const PoolLabMeasurement &measurement, void *context)
{
    DownloadContext *downloadContext = static_cast<DownloadContext *>(context);
    if (downloadContext != nullptr)
    {
        downloadContext->receivedCount++;
    }

    Serial.println("Measurement");
    Serial.print("  Source ID   : ");
    Serial.println(measurement.sourceId);
    Serial.print("  Status      : ");
    Serial.println(measurement.status);
    Serial.print("  Parameter ID: ");
    Serial.println(measurement.parameterId);
    Serial.print("  Timestamp   : ");
    Serial.println(util::TimeUtils::formatEpochUtc(measurement.timestamp));
    Serial.print("  Value       : ");
    Serial.println(measurement.value, 4);
    Serial.println();

    return true;
}

} // namespace

void setup()
{
    Serial.begin(115200);
    delay(1000);

    Serial.println();
    Serial.println("=== PoolLab DownloadMeasurements Example ===");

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

    DownloadContext context;
    error = pool.downloadMeasurementsFromDevice(onMeasurement, &context);

    Serial.print("downloadMeasurementsFromDevice() -> ");
    Serial.println(toString(error));
    Serial.print("Measurements received: ");
    Serial.println(context.receivedCount);

    pool.disconnect();
}

void loop()
{
    delay(1000);
}
