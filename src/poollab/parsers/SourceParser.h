#pragma once

#include <stddef.h>
#include <stdint.h>

#include "poollab/PoolLabError.h"
#include "poollab/models/PoolLabSource.h"

namespace poollab
{
namespace source_offsets
{

constexpr size_t Name = 0;
constexpr size_t NameLength = 24;

constexpr size_t Uuid = 24;
constexpr size_t UuidLength = 32;

constexpr size_t Index = 56;

} // namespace source_offsets

class SourceParser
{
public:
    static constexpr size_t kRecordLength = PoolLabSource::kRecordLength;
    static constexpr size_t kNameLength = PoolLabSource::kNameLength;
    static constexpr size_t kUuidLength = PoolLabSource::kUuidLength;

    static PoolLabError parseRecord(
        const uint8_t *payload,
        size_t length,
        size_t offset,
        PoolLabSource &outSource
    );

    static PoolLabError parseBlock(
        const uint8_t *payload,
        size_t length,
        PoolLabSource *outSources,
        size_t maxSources,
        size_t &outCount
    );

private:
    static uint32_t readUInt32LE(const uint8_t *data);

    static void copyAsciiField(
        char *destination,
        size_t destinationSize,
        const uint8_t *source,
        size_t sourceLength
    );
};

} // namespace poollab
