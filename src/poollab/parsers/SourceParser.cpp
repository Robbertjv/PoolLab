#include "poollab/parsers/SourceParser.h"

#include <string.h>

namespace poollab
{

PoolLabError SourceParser::parseRecord(
    const uint8_t *payload,
    size_t length,
    size_t offset,
    PoolLabSource &outSource
)
{
    outSource.clear();

    if (payload == nullptr)
    {
        return PoolLabError::ParseError;
    }

    if ((offset + kRecordLength) > length)
    {
        return PoolLabError::InvalidLength;
    }

    const uint8_t *record = payload + offset;

    memcpy(outSource.rawRecord, record, kRecordLength);
    outSource.rawRecordLength = kRecordLength;

    copyAsciiField(
        outSource.name,
        sizeof(outSource.name),
        record + source_offsets::Name,
        source_offsets::NameLength
    );

    memcpy(
        outSource.uuid,
        record + source_offsets::Uuid,
        source_offsets::UuidLength
    );

    outSource.index =
        readUInt32LE(record + source_offsets::Index);

    outSource.valid = true;
    return PoolLabError::Ok;
}

PoolLabError SourceParser::parseBlock(
    const uint8_t *payload,
    size_t length,
    PoolLabSource *outSources,
    size_t maxSources,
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

    if (recordCount > 0 && outSources == nullptr)
    {
        return PoolLabError::ParseError;
    }

    if (recordCount > maxSources)
    {
        return PoolLabError::InvalidLength;
    }

    for (size_t i = 0; i < recordCount; ++i)
    {
        PoolLabError error = parseRecord(
            payload,
            length,
            i * kRecordLength,
            outSources[i]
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

uint32_t SourceParser::readUInt32LE(const uint8_t *data)
{
    return static_cast<uint32_t>(data[0]) |
           (static_cast<uint32_t>(data[1]) << 8) |
           (static_cast<uint32_t>(data[2]) << 16) |
           (static_cast<uint32_t>(data[3]) << 24);
}

void SourceParser::copyAsciiField(
    char *destination,
    size_t destinationSize,
    const uint8_t *source,
    size_t sourceLength
)
{
    if (destination == nullptr || destinationSize == 0 || source == nullptr)
    {
        return;
    }

    memset(destination, 0, destinationSize);

    const size_t copyLength =
        (sourceLength < (destinationSize - 1))
            ? sourceLength
            : (destinationSize - 1);

    size_t writeIndex = 0;

    for (size_t i = 0; i < copyLength; ++i)
    {
        const uint8_t value = source[i];

        if (value == 0x00)
        {
            break;
        }

        destination[writeIndex++] =
            (value >= 32 && value <= 126)
                ? static_cast<char>(value)
                : '?';
    }

    destination[writeIndex] = '\0';
}

} // namespace poollab
