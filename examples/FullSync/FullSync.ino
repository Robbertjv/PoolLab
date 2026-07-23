#include <Arduino.h>

#include "PoolLab.h"
#include "poollab/util/TimeUtils.h"

using namespace poollab;

namespace
{

PoolLab pool;

struct SyncContext
{
    size_t measurementCount = 0;
    size_t knownParameterCount = 0;
};

bool onMeasurementInfo(const PoolLabMeasurementInfo &info, void *context)
{
    SyncContext *syncContext = static_cast<SyncContext *>(context);
    if (syncContext != nullptr)
    {
        syncContext->measurementCount++;
        if (info.parameterKnown)
        {
            syncContext->knownParameterCount++;
        }
    }

    Serial.println("Measurement");
    Serial.print("  Source ID   : ");
    Serial.println(info.measurement.sourceId);
    Serial.print("  Parameter ID: ");
    Serial.println(info.measurement.parameterId);
    Serial.print("  Timestamp   : ");
    Serial.println(util::TimeUtils::formatEpochUtc(info.measurement.timestamp));
    Serial.print("  Value       : ");
    Serial.println(info.measurement.value, 4);

    if (info.parameterKnown)
    {
        Serial.print("  Name        : ");
        Serial.println(info.parameter.longName);
        Serial.print("  Unit        : ");
        Serial.println(info.parameter.unit);
        Serial.print("  Scenario    : ");
        Serial.println(info.parameter.scenarioDisplayName);
    }
    else
    {
        Serial.println("  Parameter metadata not found.");
    }

    Serial.println();
    return true;
}

bool onSource(const PoolLabSource &source, void *context)
{
    (void)context;

    Serial.println("Source");
    Serial.print("  Name : ");
    Serial.println(source.name);
    Serial.print("  Index: ");
    Serial.println(source.index);
    Serial.println();
    return true;
}

} // namespace

void setup()
{
    Serial.begin(115200);
    delay(1000);

    Serial.println();
    Serial.println("=== PoolLab FullSync Example ===");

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
    if (error != PoolLabError::Ok)
    {
        Serial.println(toString(error));
        pool.disconnect();
        return;
    }

    Serial.println("Quick Info Summary");
    Serial.print("  Serial Number    : ");
    Serial.println(info.serialNumber);
    Serial.print("  Measurement Count: ");
    Serial.println(info.measurementCount);
    Serial.print("  Source Count     : ");
    Serial.println(info.sourceCount);
    Serial.println();

    SyncContext context;
    error = pool.downloadMeasurementsWithMetadata(
        info.measurementCount,
        onMeasurementInfo,
        &context
    );

    Serial.print("downloadMeasurementsWithMetadata() -> ");
    Serial.println(toString(error));
    Serial.print("Measurements received     : ");
    Serial.println(context.measurementCount);
    Serial.print("Measurements with metadata: ");
    Serial.println(context.knownParameterCount);
    Serial.println();

    error = pool.downloadSources(
        info.sourceCount,
        onSource,
        nullptr
    );

    Serial.print("downloadSources() -> ");
    Serial.println(toString(error));

    pool.disconnect();
}

void loop()
{
    delay(1000);
}
