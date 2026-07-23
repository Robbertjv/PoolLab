#include "poollab/parsers/MeasurementParser.h"

#include <string.h>

namespace poollab
{

PoolLabError MeasurementParser::parseRecord(
    const uint8_t *payload,
    size_t length,
    size_t offset,
    PoolLabMeasurement &outMeasurement
)
{
    outMeasurement.clear();

    if (payload == nullptr)
    {
        return PoolLabError::ParseError;
    }

    if (offset > length || kRecordLength > (length - offset))
    {
        return PoolLabError::InvalidLength;
    }

    const uint8_t *record = payload + offset;

    memcpy(outMeasurement.rawRecord, record, kRecordLength);
    outMeasurement.rawRecordLength = kRecordLength;

    outMeasurement.sourceId = record[measurement_offsets::SourceId];
    outMeasurement.status = record[measurement_offsets::Status];
    outMeasurement.parameterId =
        readUInt16LE(record + measurement_offsets::ParameterId);

    memcpy(
        outMeasurement.reservedBytes4To7,
        record + measurement_offsets::ReservedBytes4To7,
        sizeof(outMeasurement.reservedBytes4To7)
    );

    outMeasurement.timestamp =
        readUInt64LE(record + measurement_offsets::Timestamp);

    outMeasurement.value =
        readFloatLE(record + measurement_offsets::Value);

    memcpy(
        outMeasurement.reservedBytes20To23,
        record + measurement_offsets::ReservedBytes20To23,
        sizeof(outMeasurement.reservedBytes20To23)
    );

    outMeasurement.valid = true;
    return PoolLabError::Ok;
}

PoolLabError MeasurementParser::parseBlock(
    const uint8_t *payload,
    size_t length,
    PoolLabMeasurement *outMeasurements,
    size_t maxMeasurements,
    size_t &outCount
)
{
    outCount = 0;

    if (payload == nullptr)
    {
        return PoolLabError::ParseError;
    }

    if ((length % kRecordLength) != 0)
    {
        return PoolLabError::InvalidLength;
    }

    const size_t recordCount = length / kRecordLength;

    if (recordCount > 0 && outMeasurements == nullptr)
    {
        return PoolLabError::ParseError;
    }

    if (recordCount > maxMeasurements)
    {
        return PoolLabError::InvalidLength;
    }

    for (size_t i = 0; i < recordCount; ++i)
    {
        PoolLabError error = parseRecord(
            payload,
            length,
            i * kRecordLength,
            outMeasurements[i]
        );

        if (error != PoolLabError::Ok)
        {
            outCount = 0;
            return error;
        }
    }

    outCount = recordCount;
    return PoolLabError::Ok;
}

uint16_t MeasurementParser::readUInt16LE(const uint8_t *data)
{
    return static_cast<uint16_t>(data[0]) |
           (static_cast<uint16_t>(data[1]) << 8);
}

uint64_t MeasurementParser::readUInt64LE(const uint8_t *data)
{
    uint64_t value = 0;

    for (size_t i = 0; i < 8; ++i)
    {
        value |= (static_cast<uint64_t>(data[i]) << (8U * i));
    }

    return value;
}

float MeasurementParser::readFloatLE(const uint8_t *data)
{
    uint32_t raw =
        static_cast<uint32_t>(data[0]) |
        (static_cast<uint32_t>(data[1]) << 8) |
        (static_cast<uint32_t>(data[2]) << 16) |
        (static_cast<uint32_t>(data[3]) << 24);

    float value = 0.0f;
    memcpy(&value, &raw, sizeof(value));
    return value;
}

} // namespace poollab
