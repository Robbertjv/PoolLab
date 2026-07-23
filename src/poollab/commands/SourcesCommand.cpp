#include "poollab/commands/SourcesCommand.h"

#include <string.h>

#include "poollab/parsers/SourceParser.h"
#include "poollab/protocol/PoolLabCommandDef.h"
#include "poollab/protocol/PoolLabResponse.h"

namespace poollab
{

SourcesCommand::SourcesCommand(PoolLabProtocol &protocol) :
    protocol_(protocol)
{
}

void SourcesCommand::buildGetSourcesRequest(
    uint32_t byteOffset,
    uint32_t byteCount,
    uint8_t (&request)[kGetSourcesRequestLength]
)
{
    request[0] = command_definitions::GetSources.commandId;

    request[1] = static_cast<uint8_t>(byteOffset & 0xFFU);
    request[2] = static_cast<uint8_t>((byteOffset >> 8U) & 0xFFU);
    request[3] = static_cast<uint8_t>((byteOffset >> 16U) & 0xFFU);
    request[4] = static_cast<uint8_t>((byteOffset >> 24U) & 0xFFU);

    request[5] = static_cast<uint8_t>(byteCount & 0xFFU);
    request[6] = static_cast<uint8_t>((byteCount >> 8U) & 0xFFU);
    request[7] = static_cast<uint8_t>((byteCount >> 16U) & 0xFFU);
    request[8] = static_cast<uint8_t>((byteCount >> 24U) & 0xFFU);
}

void SourcesCommand::buildClearSourcesRequest(
    uint8_t (&request)[kSimpleRequestLength]
)
{
    request[0] = command_definitions::ClearSources.commandId;
}

void SourcesCommand::buildFlushUserDataRequest(
    uint8_t (&request)[kSimpleRequestLength]
)
{
    request[0] = command_definitions::FlushUserData.commandId;
}

PoolLabError SourcesCommand::buildAddSourceRequest(
    uint32_t sourceIndex,
    const char *sourceName,
    const uint8_t *sourceUuid,
    uint8_t (&request)[kAddSourceRequestLength]
)
{
    memset(request, 0, sizeof(request));

    if (sourceUuid == nullptr)
    {
        return PoolLabError::InvalidArgument;
    }

    size_t sourceNameLength = 0;
    if (!validateAsciiText(sourceName, PoolLabSource::kNameLength, sourceNameLength))
    {
        return PoolLabError::InvalidArgument;
    }

    request[0] = command_definitions::AddSource.commandId;
    request[1] = static_cast<uint8_t>(sourceIndex & 0xFFU);
    request[2] = static_cast<uint8_t>((sourceIndex >> 8U) & 0xFFU);
    request[3] = static_cast<uint8_t>((sourceIndex >> 16U) & 0xFFU);
    request[4] = static_cast<uint8_t>((sourceIndex >> 24U) & 0xFFU);

    if (sourceNameLength > 0)
    {
        memcpy(request + 5, sourceName, sourceNameLength);
    }

    memcpy(request + 29, sourceUuid, PoolLabSource::kUuidLength);

    return PoolLabError::Ok;
}

PoolLabError SourcesCommand::executeBlock(
    uint32_t byteOffset,
    uint32_t byteCount,
    PoolLabSource *outSources,
    size_t maxSources,
    size_t &outCount
)
{
    outCount = 0;

    if (byteCount == 0)
    {
        return PoolLabError::InvalidArgument;
    }

    if ((byteCount % kSourceRecordLength) != 0)
    {
        return PoolLabError::InvalidArgument;
    }

    if ((byteOffset + byteCount) > kMaxSourceDatabaseBytes)
    {
        return PoolLabError::InvalidArgument;
    }

    const size_t expectedRecordCount = byteCount / kSourceRecordLength;
    if (expectedRecordCount > maxSources)
    {
        return PoolLabError::InvalidLength;
    }

    uint8_t request[kGetSourcesRequestLength] = {0};
    buildGetSourcesRequest(byteOffset, byteCount, request);

    PoolLabProtocolResponse response;
    PoolLabError error = protocol_.execute(
        command_definitions::GetSources,
        request,
        sizeof(request),
        response,
        static_cast<uint16_t>(byteCount)
    );

    if (error != PoolLabError::Ok)
    {
        return error;
    }

    return SourceParser::parseBlock(
        response.payload,
        response.payloadLength,
        outSources,
        maxSources,
        outCount
    );
}

PoolLabError SourcesCommand::downloadAll(
    uint16_t sourceCount,
    SourceConsumer consumer,
    void *context,
    uint32_t maxChunkPayloadSize
)
{
    if (sourceCount == 0)
    {
        return PoolLabError::Ok;
    }

    if (sourceCount > kMaxSourceCount)
    {
        return PoolLabError::InvalidArgument;
    }

    if (consumer == nullptr)
    {
        return PoolLabError::InvalidArgument;
    }

    uint32_t chunkSize = alignChunkSizeToRecordBoundary(maxChunkPayloadSize);
    if (chunkSize == 0)
    {
        return PoolLabError::InvalidArgument;
    }

    const uint32_t totalBytes = static_cast<uint32_t>(sourceCount) * kSourceRecordLength;
    uint32_t offset = 0;

    while (offset < totalBytes)
    {
        uint32_t remaining = totalBytes - offset;
        uint32_t readSize = (remaining < chunkSize) ? remaining : chunkSize;
        readSize = alignChunkSizeToRecordBoundary(readSize);

        if (readSize == 0)
        {
            return PoolLabError::ProtocolError;
        }

        uint8_t request[kGetSourcesRequestLength] = {0};
        buildGetSourcesRequest(offset, readSize, request);

        PoolLabProtocolResponse response;
        PoolLabError error = protocol_.execute(
            command_definitions::GetSources,
            request,
            sizeof(request),
            response,
            static_cast<uint16_t>(readSize)
        );

        if (error != PoolLabError::Ok)
        {
            return error;
        }

        if ((response.payloadLength % kSourceRecordLength) != 0)
        {
            return PoolLabError::InvalidLength;
        }

        const size_t recordCount = response.payloadLength / kSourceRecordLength;

        for (size_t i = 0; i < recordCount; ++i)
        {
            PoolLabSource source;
            error = SourceParser::parseRecord(
                response.payload,
                response.payloadLength,
                i * kSourceRecordLength,
                source
            );

            if (error != PoolLabError::Ok)
            {
                return error;
            }

            if (!consumer(source, context))
            {
                return PoolLabError::ProtocolError;
            }
        }

        offset += static_cast<uint32_t>(response.payloadLength);
    }

    return PoolLabError::Ok;
}

PoolLabError SourcesCommand::clearSources()
{
    uint8_t request[kSimpleRequestLength] = {0};
    buildClearSourcesRequest(request);

    PoolLabProtocolResponse response;
    return protocol_.execute(
        command_definitions::ClearSources,
        request,
        sizeof(request),
        response,
        0
    );
}

PoolLabError SourcesCommand::addSource(
    uint32_t sourceIndex,
    const char *sourceName,
    const uint8_t *sourceUuid
)
{
    uint8_t request[kAddSourceRequestLength] = {0};

    PoolLabError error = buildAddSourceRequest(
        sourceIndex,
        sourceName,
        sourceUuid,
        request
    );

    if (error != PoolLabError::Ok)
    {
        return error;
    }

    PoolLabProtocolResponse response;
    return protocol_.execute(
        command_definitions::AddSource,
        request,
        sizeof(request),
        response,
        0
    );
}

PoolLabError SourcesCommand::flushUserData()
{
    uint8_t request[kSimpleRequestLength] = {0};
    buildFlushUserDataRequest(request);

    PoolLabProtocolResponse response;
    return protocol_.execute(
        command_definitions::FlushUserData,
        request,
        sizeof(request),
        response,
        0
    );
}

uint32_t SourcesCommand::alignChunkSizeToRecordBoundary(uint32_t requestedPayloadSize)
{
    uint32_t aligned =
        requestedPayloadSize -
        (requestedPayloadSize % kSourceRecordLength);

    if (aligned > kMaxChunkPayloadSize)
    {
        aligned = kMaxChunkPayloadSize;
    }

    return aligned;
}

bool SourcesCommand::validateAsciiText(
    const char *text,
    size_t maxLength,
    size_t &outLength
)
{
    outLength = 0;

    if (text == nullptr)
    {
        return false;
    }

    while (text[outLength] != '\0')
    {
        const uint8_t value = static_cast<uint8_t>(text[outLength]);

        if (outLength >= maxLength)
        {
            return false;
        }

        if (value < 32U || value > 126U)
        {
            return false;
        }

        ++outLength;
    }

    return true;
}

} // namespace poollab
