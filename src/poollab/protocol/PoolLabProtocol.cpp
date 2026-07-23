#include "poollab/protocol/PoolLabProtocol.h"

#include <string.h>

#include "poollab/protocol/PoolLabTrace.h"

namespace
{

bool isClearMeasurementsCompatibleExtendedResponse(
    const poollab::PoolLabCommandDefinition &definition,
    const poollab::PoolLabMisoSignal &signal
)
{
    if (definition.commandId != poollab::command_definitions::ClearMeasurements.commandId)
    {
        return false;
    }

    if (signal.responseType != poollab::kPoolLabResponseTypeExtended)
    {
        return false;
    }

    // Observed device behavior:
    // CLEAR_MEASUREMENTS may return TYPE_EXTENDED with 6 zero bytes
    // instead of the documented TYPE_SIMPLE response.
    if (signal.notificationLength != 8)
    {
        return false;
    }

    if (signal.payloadLength != 6)
    {
        return false;
    }

    for (size_t i = 2; i < signal.notificationLength; ++i)
    {
        if (signal.rawNotification[i] != 0x00)
        {
            return false;
        }
    }

    return true;
}

} // namespace

namespace poollab
{

PoolLabProtocol::PoolLabProtocol(PoolLabBLETransport &transport) :
    transport_(transport)
{
}

void PoolLabProtocol::setDefaultNotificationTimeoutMs(uint32_t timeoutMs)
{
    defaultNotificationTimeoutMs_ = timeoutMs;
}

uint32_t PoolLabProtocol::getDefaultNotificationTimeoutMs() const
{
    return defaultNotificationTimeoutMs_;
}

PoolLabError PoolLabProtocol::execute(
    const PoolLabCommandDefinition &definition,
    const uint8_t *request,
    size_t requestLength,
    PoolLabProtocolResponse &response,
    uint16_t expectedPayloadLengthOverride,
    uint32_t notificationTimeoutMs
)
{
    response.clear();
    lastSignal_.clear();

    if (!transport_.isConnected())
    {
        return PoolLabError::NotConnected;
    }

    if (request == nullptr || requestLength == 0)
    {
        return PoolLabError::ProtocolError;
    }

    const uint16_t expectedPayloadLength = resolveExpectedPayloadLength(
        definition,
        expectedPayloadLengthOverride
    );

#if defined(POOLLAB_PROTOCOL_TRACE)
    PoolLabTransactionTimings timings;
    timings.clear();
    const uint32_t totalStartMs = millis();
    uint32_t stepStartMs = 0;

    PoolLabTrace::commandTx(Serial, definition, request, requestLength);
#endif

    transport_.clearNotification();

#if defined(POOLLAB_PROTOCOL_TRACE)
    stepStartMs = millis();
#endif

    PoolLabError error = transport_.writeCommandCharacteristic(
        request,
        requestLength,
        false
    );

#if defined(POOLLAB_PROTOCOL_TRACE)
    timings.commandWriteMs = millis() - stepStartMs;
#endif

    if (error != PoolLabError::Ok)
    {
#if defined(POOLLAB_PROTOCOL_TRACE)
        timings.totalMs = millis() - totalStartMs;
        PoolLabTrace::transactionStatistics(Serial, timings);
#endif
        return error;
    }

    PoolLabNotificationFrame notificationFrame;
    notificationFrame.clear();

#if defined(POOLLAB_PROTOCOL_TRACE)
    stepStartMs = millis();
#endif

    error = transport_.waitForNotification(
        notificationFrame,
        (notificationTimeoutMs == 0)
            ? defaultNotificationTimeoutMs_
            : notificationTimeoutMs
    );

#if defined(POOLLAB_PROTOCOL_TRACE)
    timings.notificationWaitMs = millis() - stepStartMs;
#endif

    if (error != PoolLabError::Ok)
    {
#if defined(POOLLAB_PROTOCOL_TRACE)
        timings.totalMs = millis() - totalStartMs;
        PoolLabTrace::transactionStatistics(Serial, timings);
#endif
        return error;
    }

    error = parseMisoSignal(notificationFrame, lastSignal_);
    if (error != PoolLabError::Ok)
    {
#if defined(POOLLAB_PROTOCOL_TRACE)
        timings.totalMs = millis() - totalStartMs;
        PoolLabTrace::transactionStatistics(Serial, timings);
#endif
        return error;
    }

#if defined(POOLLAB_PROTOCOL_TRACE)
    PoolLabTrace::notificationRx(Serial, lastSignal_);
#endif

    error = validateSignal(definition, lastSignal_, expectedPayloadLength);
    if (error != PoolLabError::Ok)
    {
#if defined(POOLLAB_PROTOCOL_TRACE)
        timings.totalMs = millis() - totalStartMs;
        PoolLabTrace::transactionStatistics(Serial, timings);
#endif
        return error;
    }

    response.signal = lastSignal_;

    if (lastSignal_.responseType == kPoolLabResponseTypeSimple)
    {
        response.payloadLength = 0;
        response.valid = true;
#if defined(POOLLAB_PROTOCOL_TRACE)
        timings.totalMs = millis() - totalStartMs;
        PoolLabTrace::transactionStatistics(Serial, timings);
#endif
        return PoolLabError::Ok;
    }

    if (lastSignal_.responseType == kPoolLabResponseTypeExtended)
    {
        const size_t extendedLength =
            (lastSignal_.notificationLength > 2)
                ? (lastSignal_.notificationLength - 2)
                : 0;

        if (extendedLength > PoolLabProtocolResponse::kMaxPayloadLength)
        {
#if defined(POOLLAB_PROTOCOL_TRACE)
            timings.totalMs = millis() - totalStartMs;
            PoolLabTrace::transactionStatistics(Serial, timings);
#endif
            return PoolLabError::InvalidLength;
        }

        if (extendedLength > 0)
        {
            memcpy(
                response.payload,
                lastSignal_.rawNotification + 2,
                extendedLength
            );
        }

        response.payloadLength = extendedLength;
        response.valid = true;

#if defined(POOLLAB_PROTOCOL_TRACE)
        PoolLabTrace::responseRx(Serial, response.payload, response.payloadLength);
        timings.totalMs = millis() - totalStartMs;
        PoolLabTrace::transactionStatistics(Serial, timings);
#endif

        return PoolLabError::Ok;
    }

    if (lastSignal_.responseType != kPoolLabResponseTypeReadMiso)
    {
#if defined(POOLLAB_PROTOCOL_TRACE)
        timings.totalMs = millis() - totalStartMs;
        PoolLabTrace::transactionStatistics(Serial, timings);
#endif
        return PoolLabError::InvalidResponse;
    }

    if (lastSignal_.payloadLength > PoolLabProtocolResponse::kMaxPayloadLength)
    {
#if defined(POOLLAB_PROTOCOL_TRACE)
        PoolLabTrace::protocolError(
            Serial,
            definition,
            "Payload exceeds response buffer",
            PoolLabProtocolResponse::kMaxPayloadLength,
            lastSignal_.payloadLength
        );
        timings.totalMs = millis() - totalStartMs;
        PoolLabTrace::transactionStatistics(Serial, timings);
#endif
        return PoolLabError::InvalidLength;
    }

    size_t bytesRead = 0;

#if defined(POOLLAB_PROTOCOL_TRACE)
    stepStartMs = millis();
#endif

    error = transport_.readResponseCharacteristic(
        response.payload,
        PoolLabProtocolResponse::kMaxPayloadLength,
        bytesRead
    );

#if defined(POOLLAB_PROTOCOL_TRACE)
    timings.payloadReadMs = millis() - stepStartMs;
#endif

    if (error != PoolLabError::Ok)
    {
#if defined(POOLLAB_PROTOCOL_TRACE)
        timings.totalMs = millis() - totalStartMs;
        PoolLabTrace::transactionStatistics(Serial, timings);
#endif
        return error;
    }

    if (bytesRead != lastSignal_.payloadLength)
    {
#if defined(POOLLAB_PROTOCOL_TRACE)
        PoolLabTrace::protocolError(
            Serial,
            definition,
            "Payload length mismatch",
            lastSignal_.payloadLength,
            bytesRead
        );
        timings.totalMs = millis() - totalStartMs;
        PoolLabTrace::transactionStatistics(Serial, timings);
#endif
        return PoolLabError::InvalidLength;
    }

    response.payloadLength = bytesRead;
    response.valid = true;

#if defined(POOLLAB_PROTOCOL_TRACE)
    PoolLabTrace::responseRx(Serial, response.payload, response.payloadLength);
    timings.totalMs = millis() - totalStartMs;
    PoolLabTrace::transactionStatistics(Serial, timings);
#endif

    return PoolLabError::Ok;
}

PoolLabError PoolLabProtocol::parseMisoSignal(
    const PoolLabNotificationFrame &frame,
    PoolLabMisoSignal &signal
)
{
    signal.clear();

    if (!frame.valid)
    {
        return PoolLabError::InvalidResponse;
    }

    if (frame.length < 2)
    {
        return PoolLabError::InvalidLength;
    }

    if (frame.length > PoolLabMisoSignal::kNotificationLength)
    {
        return PoolLabError::InvalidLength;
    }

    signal.notificationLength = frame.length;
    memcpy(signal.rawNotification, frame.data, signal.notificationLength);

    signal.responseType = frame.data[0];
    signal.status = frame.data[1];

    if (signal.responseType == kPoolLabResponseTypeReadMiso)
    {
        if (frame.length < 4)
        {
            return PoolLabError::InvalidLength;
        }

        signal.payloadLength =
            static_cast<uint16_t>(frame.data[2]) |
            (static_cast<uint16_t>(frame.data[3]) << 8);
    }
    else if (signal.responseType == kPoolLabResponseTypeSimple)
    {
        signal.payloadLength = 0;
    }
    else if (signal.responseType == kPoolLabResponseTypeExtended)
    {
        signal.payloadLength =
            (frame.length > 2)
                ? static_cast<uint16_t>(frame.length - 2)
                : 0;
    }
    else
    {
        return PoolLabError::InvalidResponse;
    }

    signal.valid = true;
    return PoolLabError::Ok;
}

PoolLabError PoolLabProtocol::validateSignal(
    const PoolLabCommandDefinition &definition,
    const PoolLabMisoSignal &signal,
    uint16_t expectedPayloadLengthOverride
)
{
    if (!signal.valid)
    {
        return PoolLabError::InvalidResponse;
    }

    const bool isCompatibleClearMeasurementsExtendedResponse =
        isClearMeasurementsCompatibleExtendedResponse(definition, signal);

    if (!isCompatibleClearMeasurementsExtendedResponse &&
        definition.expectedResponseType != kPoolLabAnyResponseType &&
        signal.responseType != definition.expectedResponseType)
    {
#if defined(POOLLAB_PROTOCOL_TRACE)
        PoolLabTrace::protocolError(
            Serial,
            definition,
            "Unexpected response type",
            definition.expectedResponseType,
            signal.responseType
        );
#endif
        return PoolLabError::InvalidResponse;
    }

    const PoolLabError statusError = mapStatusToError(signal.status);
    if (statusError != PoolLabError::Ok)
    {
#if defined(POOLLAB_PROTOCOL_TRACE)
        PoolLabTrace::protocolError(
            Serial,
            definition,
            "Unexpected status",
            0x01,
            signal.status
        );
#endif
        return statusError;
    }

    if (!isCompatibleClearMeasurementsExtendedResponse &&
        expectedPayloadLengthOverride != kPoolLabVariableLength)
    {
        if (definition.requireExactPayloadLength)
        {
            if (signal.payloadLength != expectedPayloadLengthOverride)
            {
#if defined(POOLLAB_PROTOCOL_TRACE)
                PoolLabTrace::protocolError(
                    Serial,
                    definition,
                    "Unexpected payload length",
                    expectedPayloadLengthOverride,
                    signal.payloadLength
                );
#endif
                return PoolLabError::InvalidLength;
            }
        }
        else
        {
            if (signal.payloadLength < expectedPayloadLengthOverride)
            {
#if defined(POOLLAB_PROTOCOL_TRACE)
                PoolLabTrace::protocolError(
                    Serial,
                    definition,
                    "Unexpected payload length",
                    expectedPayloadLengthOverride,
                    signal.payloadLength
                );
#endif
                return PoolLabError::InvalidLength;
            }
        }
    }

    return PoolLabError::Ok;
}

PoolLabError PoolLabProtocol::mapStatusToError(uint8_t status)
{
    switch (status)
    {
        case 0x01:
            return PoolLabError::Ok;
        case 0x02:
            return PoolLabError::UnsupportedCommand;
        case 0x05:
            return PoolLabError::InvalidArgument;
        case 0x40:
            return PoolLabError::DeviceBusy;
        default:
            return PoolLabError::ProtocolError;
    }
}

const PoolLabMisoSignal &PoolLabProtocol::getLastSignal() const
{
    return lastSignal_;
}

uint8_t PoolLabProtocol::getLastStatus() const
{
    return lastSignal_.status;
}

uint16_t PoolLabProtocol::resolveExpectedPayloadLength(
    const PoolLabCommandDefinition &definition,
    uint16_t overrideLength
) const
{
    return (overrideLength != kPoolLabVariableLength)
        ? overrideLength
        : definition.expectedPayloadLength;
}

} // namespace poollab
