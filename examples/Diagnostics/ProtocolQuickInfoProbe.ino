#include <Arduino.h>

#include "poollab/PoolLabError.h"
#include "poollab/protocol/PoolLabCommandDef.h"
#include "poollab/protocol/PoolLabProtocol.h"
#include "poollab/protocol/PoolLabResponse.h"
#include "poollab/transport/PoolLabBLETransport.h"
#include "poollab/util/HexDump.h"

using namespace poollab;

namespace
{

PoolLabBLETransport transport;
PoolLabProtocol *protocol = nullptr;

} // namespace

void setup()
{
    Serial.begin(115200);
    delay(1000);

    Serial.println();
    Serial.println("=== PoolLab Diagnostic: ProtocolQuickInfoProbe ===");

    PoolLabError error = transport.begin();
    if (error != PoolLabError::Ok) return;
    error = transport.scanForDevice();
    if (error != PoolLabError::Ok) return;
    error = transport.connect();
    if (error != PoolLabError::Ok) return;

    static PoolLabProtocol protocolInstance(transport);
    protocol = &protocolInstance;

    uint8_t request[1] = { command_definitions::GetQuickInfo.commandId };
    PoolLabProtocolResponse response;

    error = protocol->execute(
        command_definitions::GetQuickInfo,
        request,
        sizeof(request),
        response,
        128
    );

    Serial.print("execute(GET_QUICK_INFO) -> ");
    Serial.println(toString(error));

    if (error == PoolLabError::Ok)
    {
        util::HexDump::print(Serial, response.payload, response.payloadLength);
    }

    transport.disconnect();
}

void loop()
{
    delay(1000);
}
