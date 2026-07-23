#pragma once

#include <stddef.h>
#include <stdint.h>

#include "poollab/PoolLabError.h"
#include "poollab/models/PoolLabMeasurement.h"

namespace poollab
{
namespace measurement_offsets
{

constexpr size_t SourceId = 0;
constexpr size_t Status = 1;
constexpr size_t ParameterId = 2;
constexpr size_t ReservedBytes4To7 = 4;
constexpr size_t Timestamp = 8;
constexpr size_t Value = 16;
constexpr size_t ReservedBytes20To23 = 20;

} // namespace measurement_offsets

class MeasurementParser
{
public:
    static constexpr size_t kRecordLength = PoolLabMeasurement::kRecordLength;

    static PoolLabError parseRecord(
        const uint8_t *payload,
        size_t length,
        size_t offset,
        PoolLabMeasurement &outMeasurement
    );

    static PoolLabError parseBlock(
        const uint8_t *payload,
        size_t length,
        PoolLabMeasurement *outMeasurements,
        size_t maxMeasurements,
        size_t &outCount
    );

private:
    static uint16_t readUInt16LE(const uint8_t *data);
    static uint64_t readUInt64LE(const uint8_t *data);
    static float readFloatLE(const uint8_t *data);
};

} // namespace poollab
