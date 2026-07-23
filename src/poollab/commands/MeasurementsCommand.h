#pragma once

#include <stddef.h>
#include <stdint.h>

#include "poollab/PoolLabError.h"
#include "poollab/models/PoolLabMeasurement.h"
#include "poollab/protocol/PoolLabProtocol.h"

namespace poollab
{

class MeasurementsCommand
{
public:
    using MeasurementConsumer = bool (*)(const PoolLabMeasurement &measurement, void *context);

    static constexpr size_t kRequestLength = 9;
    static constexpr uint32_t kDefaultMaxChunkPayloadSize = 480;
    static constexpr uint32_t kMaxMeasurementCount = 1024;
    static constexpr uint32_t kMaxMeasurementDatabaseBytes =
        kMaxMeasurementCount * PoolLabMeasurement::kRecordLength;

    explicit MeasurementsCommand(PoolLabProtocol &protocol);

    static void buildRequest(
        uint32_t byteOffset,
        uint32_t byteCount,
        uint8_t (&request)[kRequestLength]
    );

    PoolLabError executeBlock(
        uint32_t byteOffset,
        uint32_t byteCount,
        PoolLabMeasurement *outMeasurements,
        size_t maxMeasurements,
        size_t &outCount
    );

    PoolLabError downloadAll(
        uint16_t measurementCount,
        MeasurementConsumer consumer,
        void *context = nullptr,
        uint32_t maxChunkPayloadSize = kDefaultMaxChunkPayloadSize
    );

private:
    static uint32_t alignChunkSizeToRecordBoundary(uint32_t requestedPayloadSize);

private:
    PoolLabProtocol &protocol_;
};

} // namespace poollab
