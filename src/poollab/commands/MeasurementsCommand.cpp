#include "poollab/commands/MeasurementsCommand.h"

#include "poollab/parsers/MeasurementParser.h"
#include "poollab/protocol/PoolLabCommandDef.h"
#include "poollab/protocol/PoolLabResponse.h"

namespace poollab
{

MeasurementsCommand::MeasurementsCommand(PoolLabProtocol &protocol) :
    protocol_(protocol)
{
}

void MeasurementsCommand::buildRequest(
    uint32_t byteOffset,
    uint32_t byteCount,
    uint8_t (&request)[kRequestLength]
)
{
    request[0] = command_definitions::GetMeasurements.commandId;

    request[1] = static_cast<uint8_t>(byteOffset & 0xFFU);
    request[2] = static_cast<uint8_t>((byteOffset >> 8U) & 0xFFU);
    request[3] = static_cast<uint8_t>((byteOffset >> 16U) & 0xFFU);
    request[4] = static_cast<uint8_t>((byteOffset >> 24U) & 0xFFU);

    request[5] = static_cast<uint8_t>(byteCount & 0xFFU);
    request[6] = static_cast<uint8_t>((byteCount >> 8U) & 0xFFU);
    request[7] = static_cast<uint8_t>((byteCount >> 16U) & 0xFFU);
    request[8] = static_cast<uint8_t>((byteCount >> 24U) & 0xFFU);
}

PoolLabError MeasurementsCommand::executeBlock(
    uint32_t byteOffset,
    uint32_t byteCount,
    PoolLabMeasurement *outMeasurements,
    size_t maxMeasurements,
    size_t &outCount
)
{
    outCount = 0;

    if (byteCount == 0)
    {
        return PoolLabError::InvalidArgument;
    }

    if ((byteCount % PoolLabMeasurement::kRecordLength) != 0)
    {
        return PoolLabError::InvalidArgument;
    }

    if ((byteOffset + byteCount) > kMaxMeasurementDatabaseBytes)
    {
        return PoolLabError::InvalidArgument;
    }

    const size_t expectedRecordCount =
        byteCount / PoolLabMeasurement::kRecordLength;

    if (expectedRecordCount > maxMeasurements)
    {
        return PoolLabError::InvalidLength;
    }

    uint8_t request[kRequestLength] = {0};
    buildRequest(byteOffset, byteCount, request);

    PoolLabProtocolResponse response;

    PoolLabError error = protocol_.execute(
        command_definitions::GetMeasurements,
        request,
        sizeof(request),
        response,
        static_cast<uint16_t>(byteCount)
    );

    if (error != PoolLabError::Ok)
    {
        return error;
    }

    return MeasurementParser::parseBlock(
        response.payload,
        response.payloadLength,
        outMeasurements,
        maxMeasurements,
        outCount
    );
}

PoolLabError MeasurementsCommand::downloadAll(
    uint16_t measurementCount,
    MeasurementConsumer consumer,
    void *context,
    uint32_t maxChunkPayloadSize
)
{
    if (measurementCount == 0)
    {
        return PoolLabError::Ok;
    }

    if (measurementCount > kMaxMeasurementCount)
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

    const uint32_t totalBytes =
        static_cast<uint32_t>(measurementCount) *
        static_cast<uint32_t>(PoolLabMeasurement::kRecordLength);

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

        uint8_t request[kRequestLength] = {0};
        buildRequest(offset, readSize, request);

        PoolLabProtocolResponse response;
        PoolLabError error = protocol_.execute(
            command_definitions::GetMeasurements,
            request,
            sizeof(request),
            response,
            static_cast<uint16_t>(readSize)
        );

        if (error != PoolLabError::Ok)
        {
            return error;
        }

        if ((response.payloadLength % PoolLabMeasurement::kRecordLength) != 0)
        {
            return PoolLabError::InvalidLength;
        }

        const size_t recordCount =
            response.payloadLength / PoolLabMeasurement::kRecordLength;

        for (size_t i = 0; i < recordCount; ++i)
        {
            PoolLabMeasurement measurement;
            error = MeasurementParser::parseRecord(
                response.payload,
                response.payloadLength,
                i * PoolLabMeasurement::kRecordLength,
                measurement
            );

            if (error != PoolLabError::Ok)
            {
                return error;
            }

            if (!consumer(measurement, context))
            {
                return PoolLabError::ProtocolError;
            }
        }

        offset += static_cast<uint32_t>(response.payloadLength);
    }

    return PoolLabError::Ok;
}

uint32_t MeasurementsCommand::alignChunkSizeToRecordBoundary(uint32_t requestedPayloadSize)
{
    const uint32_t aligned =
        requestedPayloadSize -
        (requestedPayloadSize % static_cast<uint32_t>(PoolLabMeasurement::kRecordLength));

    return (aligned > kDefaultMaxChunkPayloadSize)
        ? kDefaultMaxChunkPayloadSize
        : aligned;
}

} // namespace poollab
