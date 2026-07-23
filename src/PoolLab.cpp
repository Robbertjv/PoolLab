#include "PoolLab.h"

namespace poollab
{

PoolLab::PoolLab() :
    transport_(),
    protocol_(transport_),
    batteryCommand_(protocol_),
    quickInfoCommand_(protocol_),
    measurementsCommand_(protocol_),
    clearMeasurementsCommand_(protocol_),
    sourcesCommand_(protocol_),
    dateTimeCommand_(protocol_)
{
}

PoolLab::PoolLab(const PoolLabBLETransportConfig &config) :
    transport_(config),
    protocol_(transport_),
    batteryCommand_(protocol_),
    quickInfoCommand_(protocol_),
    measurementsCommand_(protocol_),
    clearMeasurementsCommand_(protocol_),
    sourcesCommand_(protocol_),
    dateTimeCommand_(protocol_)
{
}

void PoolLab::setTransportConfig(const PoolLabBLETransportConfig &config)
{
    transport_.setConfig(config);
}

const PoolLabBLETransportConfig &PoolLab::getTransportConfig() const
{
    return transport_.getConfig();
}

void PoolLab::setNotificationTimeoutMs(uint32_t timeoutMs)
{
    protocol_.setDefaultNotificationTimeoutMs(timeoutMs);
}

uint32_t PoolLab::getNotificationTimeoutMs() const
{
    return protocol_.getDefaultNotificationTimeoutMs();
}

PoolLabError PoolLab::begin()
{
    return transport_.begin();
}

void PoolLab::end()
{
    transport_.end();
}

PoolLabError PoolLab::scan()
{
    return transport_.scanForDevice();
}

bool PoolLab::hasDiscoveredDevice() const
{
    return transport_.hasDiscoveredDevice();
}

const PoolLabDiscoveredDevice &PoolLab::getLastDiscoveredDevice() const
{
    return transport_.getLastDiscoveredDevice();
}

PoolLabError PoolLab::connect()
{
    return transport_.connect();
}

void PoolLab::disconnect()
{
    transport_.disconnect();
}

bool PoolLab::isConnected() const
{
    return transport_.isConnected();
}

PoolLabError PoolLab::getBatteryVoltage(uint32_t &outBatteryMillivolts)
{
    return batteryCommand_.execute(outBatteryMillivolts);
}

PoolLabError PoolLab::getQuickInfo(PoolLabQuickInfo &outInfo)
{
    return quickInfoCommand_.execute(outInfo);
}

PoolLabError PoolLab::getMeasurementsBlock(
    uint32_t byteOffset,
    uint32_t byteCount,
    PoolLabMeasurement *outMeasurements,
    size_t maxMeasurements,
    size_t &outCount
)
{
    return measurementsCommand_.executeBlock(
        byteOffset,
        byteCount,
        outMeasurements,
        maxMeasurements,
        outCount
    );
}

PoolLabError PoolLab::downloadMeasurements(
    uint16_t measurementCount,
    MeasurementConsumer consumer,
    void *context,
    uint32_t maxChunkPayloadSize
)
{
    return measurementsCommand_.downloadAll(
        measurementCount,
        consumer,
        context,
        maxChunkPayloadSize
    );
}

PoolLabError PoolLab::downloadMeasurementsFromDevice(
    MeasurementConsumer consumer,
    void *context,
    uint32_t maxChunkPayloadSize
)
{
    PoolLabQuickInfo quickInfo;
    PoolLabError error = getQuickInfo(quickInfo);
    if (error != PoolLabError::Ok)
    {
        return error;
    }

    return downloadMeasurements(
        quickInfo.measurementCount,
        consumer,
        context,
        maxChunkPayloadSize
    );
}

PoolLabError PoolLab::downloadMeasurementsWithMetadata(
    uint16_t measurementCount,
    MeasurementInfoConsumer consumer,
    void *context,
    uint32_t maxChunkPayloadSize
)
{
    if (consumer == nullptr)
    {
        return PoolLabError::ProtocolError;
    }

    EnrichedDownloadContext enrichedContext;
    enrichedContext.consumer = consumer;
    enrichedContext.userContext = context;

    return measurementsCommand_.downloadAll(
        measurementCount,
        forwardMeasurementWithMetadata,
        &enrichedContext,
        maxChunkPayloadSize
    );
}

PoolLabError PoolLab::downloadMeasurementsWithMetadataFromDevice(
    MeasurementInfoConsumer consumer,
    void *context,
    uint32_t maxChunkPayloadSize
)
{
    if (consumer == nullptr)
    {
        return PoolLabError::ProtocolError;
    }

    PoolLabQuickInfo quickInfo;
    PoolLabError error = getQuickInfo(quickInfo);
    if (error != PoolLabError::Ok)
    {
        return error;
    }

    return downloadMeasurementsWithMetadata(
        quickInfo.measurementCount,
        consumer,
        context,
        maxChunkPayloadSize
    );
}

PoolLabError PoolLab::clearMeasurements()
{
    return clearMeasurementsCommand_.execute();
}

PoolLabError PoolLab::getSourcesBlock(
    uint32_t byteOffset,
    uint32_t byteCount,
    PoolLabSource *outSources,
    size_t maxSources,
    size_t &outCount
)
{
    return sourcesCommand_.executeBlock(
        byteOffset,
        byteCount,
        outSources,
        maxSources,
        outCount
    );
}

PoolLabError PoolLab::downloadSources(
    uint16_t sourceCount,
    SourceConsumer consumer,
    void *context,
    uint32_t maxChunkPayloadSize
)
{
    return sourcesCommand_.downloadAll(
        sourceCount,
        consumer,
        context,
        maxChunkPayloadSize
    );
}

PoolLabError PoolLab::downloadSourcesFromDevice(
    SourceConsumer consumer,
    void *context,
    uint32_t maxChunkPayloadSize
)
{
    PoolLabQuickInfo quickInfo;
    PoolLabError error = getQuickInfo(quickInfo);
    if (error != PoolLabError::Ok)
    {
        return error;
    }

    return downloadSources(
        quickInfo.sourceCount,
        consumer,
        context,
        maxChunkPayloadSize
    );
}

PoolLabError PoolLab::clearSources()
{
    return sourcesCommand_.clearSources();
}

PoolLabError PoolLab::addSource(
    uint32_t sourceIndex,
    const char *sourceName,
    const uint8_t *sourceUuid
)
{
    return sourcesCommand_.addSource(
        sourceIndex,
        sourceName,
        sourceUuid
    );
}

PoolLabError PoolLab::flushUserData()
{
    return sourcesCommand_.flushUserData();
}

PoolLabError PoolLab::getTimezone(
    char *outTimezone,
    size_t outTimezoneSize
)
{
    return dateTimeCommand_.getTimezone(
        outTimezone,
        outTimezoneSize
    );
}

PoolLabError PoolLab::setEpochTime(uint64_t epochSeconds)
{
    return dateTimeCommand_.setEpochTime(epochSeconds);
}

PoolLabError PoolLab::setTimezone(const char *timezone)
{
    return dateTimeCommand_.setTimezone(timezone);
}

size_t PoolLab::getParameterCount() const
{
    return PoolLabParameterRegistry::getCount();
}

const PoolLabParameter *PoolLab::findParameterById(uint16_t parameterId) const
{
    return PoolLabParameterRegistry::findById(parameterId);
}

const PoolLabParameter *PoolLab::findParameterByShortName(const char *shortName) const
{
    return PoolLabParameterRegistry::findByShortName(shortName);
}

const PoolLabParameter *PoolLab::findParameterByScenarioName(const char *scenarioName) const
{
    return PoolLabParameterRegistry::findByScenarioName(scenarioName);
}

bool PoolLab::forwardMeasurementWithMetadata(
    const PoolLabMeasurement &measurement,
    void *context
)
{
    EnrichedDownloadContext *enrichedContext =
        static_cast<EnrichedDownloadContext *>(context);

    if (enrichedContext == nullptr || enrichedContext->consumer == nullptr)
    {
        return false;
    }

    PoolLabMeasurementInfo info;
    if (!PoolLabParameterRegistry::enrichMeasurement(measurement, info))
    {
        return false;
    }

    return enrichedContext->consumer(
        info,
        enrichedContext->userContext
    );
}

} // namespace poollab
