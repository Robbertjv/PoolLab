#pragma once

#include <stddef.h>
#include <stdint.h>

#include "poollab/PoolLabError.h"
#include "poollab/models/PoolLabSource.h"
#include "poollab/protocol/PoolLabProtocol.h"

namespace poollab
{

class SourcesCommand
{
public:
    using SourceConsumer = bool (*)(const PoolLabSource &source, void *context);

    static constexpr size_t kGetSourcesRequestLength = 9;
    static constexpr size_t kSimpleRequestLength = 1;
    static constexpr size_t kAddSourceRequestLength = 61;

    static constexpr uint32_t kSourceRecordLength = PoolLabSource::kRecordLength;
    static constexpr uint32_t kMaxChunkPayloadSize = 480;
    static constexpr uint32_t kMaxSourceCount = 20;
    static constexpr uint32_t kMaxSourceDatabaseBytes =
        kSourceRecordLength * kMaxSourceCount;

    explicit SourcesCommand(PoolLabProtocol &protocol);

    static void buildGetSourcesRequest(
        uint32_t byteOffset,
        uint32_t byteCount,
        uint8_t (&request)[kGetSourcesRequestLength]
    );

    static void buildClearSourcesRequest(
        uint8_t (&request)[kSimpleRequestLength]
    );

    static void buildFlushUserDataRequest(
        uint8_t (&request)[kSimpleRequestLength]
    );

    static PoolLabError buildAddSourceRequest(
        uint32_t sourceIndex,
        const char *sourceName,
        const uint8_t *sourceUuid,
        uint8_t (&request)[kAddSourceRequestLength]
    );

    PoolLabError executeBlock(
        uint32_t byteOffset,
        uint32_t byteCount,
        PoolLabSource *outSources,
        size_t maxSources,
        size_t &outCount
    );

    PoolLabError downloadAll(
        uint16_t sourceCount,
        SourceConsumer consumer,
        void *context = nullptr,
        uint32_t maxChunkPayloadSize = kMaxChunkPayloadSize
    );

    PoolLabError clearSources();
    PoolLabError addSource(
        uint32_t sourceIndex,
        const char *sourceName,
        const uint8_t *sourceUuid
    );
    PoolLabError flushUserData();

private:
    static uint32_t alignChunkSizeToRecordBoundary(uint32_t requestedPayloadSize);
    static bool validateAsciiText(const char *text, size_t maxLength, size_t &outLength);

private:
    PoolLabProtocol &protocol_;
};

} // namespace poollab
