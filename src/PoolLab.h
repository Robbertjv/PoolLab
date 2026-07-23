#pragma once

#include <stddef.h>
#include <stdint.h>

#include "poollab/PoolLabError.h"
#include "poollab/commands/BatteryCommand.h"
#include "poollab/commands/ClearMeasurementsCommand.h"
#include "poollab/commands/DateTimeCommand.h"
#include "poollab/commands/MeasurementsCommand.h"
#include "poollab/commands/QuickInfoCommand.h"
#include "poollab/commands/SourcesCommand.h"
#include "poollab/models/PoolLabMeasurement.h"
#include "poollab/models/PoolLabMeasurementInfo.h"
#include "poollab/models/PoolLabParameter.h"
#include "poollab/models/PoolLabQuickInfo.h"
#include "poollab/models/PoolLabSource.h"
#include "poollab/parameters/PoolLabParameterRegistry.h"
#include "poollab/protocol/PoolLabProtocol.h"
#include "poollab/transport/PoolLabBLETransport.h"
#include "poollab/transport/PoolLabBLETransportTypes.h"

namespace poollab
{

class PoolLab
{
public:
    using MeasurementConsumer = MeasurementsCommand::MeasurementConsumer;
    using SourceConsumer = SourcesCommand::SourceConsumer;
    using MeasurementInfoConsumer = bool (*)(const PoolLabMeasurementInfo &info, void *context);

    PoolLab();
    explicit PoolLab(const PoolLabBLETransportConfig &config);

    void setTransportConfig(const PoolLabBLETransportConfig &config);
    const PoolLabBLETransportConfig &getTransportConfig() const;

    void setNotificationTimeoutMs(uint32_t timeoutMs);
    uint32_t getNotificationTimeoutMs() const;

    PoolLabError begin();
    void end();

    PoolLabError scan();
    bool hasDiscoveredDevice() const;
    const PoolLabDiscoveredDevice &getLastDiscoveredDevice() const;

    PoolLabError connect();
    void disconnect();
    bool isConnected() const;

    PoolLabError getBatteryVoltage(uint32_t &outBatteryMillivolts);

    PoolLabError getQuickInfo(PoolLabQuickInfo &outInfo);

    PoolLabError getMeasurementsBlock(
        uint32_t byteOffset,
        uint32_t byteCount,
        PoolLabMeasurement *outMeasurements,
        size_t maxMeasurements,
        size_t &outCount
    );

    PoolLabError downloadMeasurements(
        uint16_t measurementCount,
        MeasurementConsumer consumer,
        void *context = nullptr,
        uint32_t maxChunkPayloadSize = MeasurementsCommand::kDefaultMaxChunkPayloadSize
    );

    PoolLabError downloadMeasurementsFromDevice(
        MeasurementConsumer consumer,
        void *context = nullptr,
        uint32_t maxChunkPayloadSize = MeasurementsCommand::kDefaultMaxChunkPayloadSize
    );

    PoolLabError downloadMeasurementsWithMetadata(
        uint16_t measurementCount,
        MeasurementInfoConsumer consumer,
        void *context = nullptr,
        uint32_t maxChunkPayloadSize = MeasurementsCommand::kDefaultMaxChunkPayloadSize
    );

    PoolLabError downloadMeasurementsWithMetadataFromDevice(
        MeasurementInfoConsumer consumer,
        void *context = nullptr,
        uint32_t maxChunkPayloadSize = MeasurementsCommand::kDefaultMaxChunkPayloadSize
    );

    PoolLabError clearMeasurements();

    PoolLabError getSourcesBlock(
        uint32_t byteOffset,
        uint32_t byteCount,
        PoolLabSource *outSources,
        size_t maxSources,
        size_t &outCount
    );

    PoolLabError downloadSources(
        uint16_t sourceCount,
        SourceConsumer consumer,
        void *context = nullptr,
        uint32_t maxChunkPayloadSize = SourcesCommand::kMaxChunkPayloadSize
    );

    PoolLabError downloadSourcesFromDevice(
        SourceConsumer consumer,
        void *context = nullptr,
        uint32_t maxChunkPayloadSize = SourcesCommand::kMaxChunkPayloadSize
    );

    PoolLabError clearSources();
    PoolLabError addSource(
        uint32_t sourceIndex,
        const char *sourceName,
        const uint8_t *sourceUuid
    );
    PoolLabError flushUserData();

    PoolLabError getTimezone(
        char *outTimezone,
        size_t outTimezoneSize
    );
    PoolLabError setEpochTime(uint64_t epochSeconds);
    PoolLabError setTimezone(const char *timezone);

    size_t getParameterCount() const;
    const PoolLabParameter *findParameterById(uint16_t parameterId) const;
    // Returns nullptr if no unique match exists.
    const PoolLabParameter *findParameterByShortName(const char *shortName) const;
    // Returns nullptr if no unique match exists.
    const PoolLabParameter *findParameterByScenarioName(const char *scenarioName) const;

private:
    struct EnrichedDownloadContext
    {
        MeasurementInfoConsumer consumer = nullptr;
        void *userContext = nullptr;
    };

    static bool forwardMeasurementWithMetadata(
        const PoolLabMeasurement &measurement,
        void *context
    );

private:
    PoolLabBLETransport transport_;
    PoolLabProtocol protocol_;
    BatteryCommand batteryCommand_;
    QuickInfoCommand quickInfoCommand_;
    MeasurementsCommand measurementsCommand_;
    ClearMeasurementsCommand clearMeasurementsCommand_;
    SourcesCommand sourcesCommand_;
    DateTimeCommand dateTimeCommand_;
};

} // namespace poollab
