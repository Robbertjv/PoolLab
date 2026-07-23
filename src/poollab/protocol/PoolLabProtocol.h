#pragma once

#include <stddef.h>
#include <stdint.h>

#include "poollab/PoolLabError.h"
#include "poollab/protocol/PoolLabCommandDef.h"
#include "poollab/protocol/PoolLabResponse.h"
#include "poollab/transport/PoolLabBLETransport.h"
#include "poollab/transport/PoolLabBLETransportTypes.h"

namespace poollab
{

class PoolLabProtocol
{
public:
    explicit PoolLabProtocol(PoolLabBLETransport &transport);

    void setDefaultNotificationTimeoutMs(uint32_t timeoutMs);
    uint32_t getDefaultNotificationTimeoutMs() const;

    PoolLabError execute(
        const PoolLabCommandDefinition &definition,
        const uint8_t *request,
        size_t requestLength,
        PoolLabProtocolResponse &response,
        uint16_t expectedPayloadLengthOverride = kPoolLabVariableLength,
        uint32_t notificationTimeoutMs = 0
    );

    static PoolLabError parseMisoSignal(
        const PoolLabNotificationFrame &frame,
        PoolLabMisoSignal &signal
    );

    static PoolLabError validateSignal(
        const PoolLabCommandDefinition &definition,
        const PoolLabMisoSignal &signal,
        uint16_t expectedPayloadLengthOverride = kPoolLabVariableLength
    );

    static PoolLabError mapStatusToError(uint8_t status);

    const PoolLabMisoSignal &getLastSignal() const;
    uint8_t getLastStatus() const;

private:
    uint16_t resolveExpectedPayloadLength(
        const PoolLabCommandDefinition &definition,
        uint16_t overrideLength
    ) const;

private:
    PoolLabBLETransport &transport_;
    uint32_t defaultNotificationTimeoutMs_ = 5000;
    PoolLabMisoSignal lastSignal_;
};

} // namespace poollab
