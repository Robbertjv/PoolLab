#include <Arduino.h>

#include "poollab/PoolLabError.h"
#include "poollab/protocol/PoolLabCommandDef.h"
#include "poollab/protocol/PoolLabProtocol.h"
#include "poollab/protocol/PoolLabResponse.h"
#include "poollab/transport/PoolLabBLETransport.h"

using namespace poollab;

namespace
{

PoolLabBLETransport transport;
PoolLabProtocol *protocol = nullptr;

constexpr PoolLabCommandDefinition GetBatteryVoltageDefinition = {
    "GET_BATTERY_VOLTAGE",
    0x03,
    kPoolLabResponseTypeExtended,
    6,
    true
};

uint32_t readUInt32LE(const uint8_t *data)
{
    return static_cast<uint32_t>(data[0]) |
           (static_cast<uint32_t>(data[1]) << 8) |
           (static_cast<uint32_t>(data[2]) << 16) |
           (static_cast<uint32_t>(data[3]) << 24);
}

} // namespace

void setup()
{
    Serial.begin(115200);
    delay(1000);

    Serial.println();
    Serial.println("=== PoolLab BatteryVoltage Example ===");

    PoolLabError error = transport.begin();
    if (error != PoolLabError::Ok)
    {
        Serial.print("begin() -> ");
        Serial.println(toString(error));
        return;
    }

    error = transport.scanForDevice();
    if (error != PoolLabError::Ok)
    {
        Serial.print("scanForDevice() -> ");
        Serial.println(toString(error));
        return;
    }

    error = transport.connect();
    if (error != PoolLabError::Ok)
    {
        Serial.print("connect() -> ");
        Serial.println(toString(error));
        return;
    }

    static PoolLabProtocol protocolInstance(transport);
    protocol = &protocolInstance;

    uint8_t request[1] = { GetBatteryVoltageDefinition.commandId };
    PoolLabProtocolResponse response;

    error = protocol->execute(
        GetBatteryVoltageDefinition,
        request,
        sizeof(request),
        response,
        6
    );

    Serial.print("execute(GET_BATTERY_VOLTAGE) -> ");
    Serial.println(toString(error));

    if (error == PoolLabError::Ok)
    {
        if (response.payloadLength >= 4)
        {
            const uint32_t batteryMillivolts = readUInt32LE(response.payload);

            Serial.print("Battery Voltage: ");
            Serial.print(batteryMillivolts);
            Serial.println(" mV");

            if (batteryMillivolts < 3700)
            {
                Serial.println("Warning: battery below recommended connection threshold (3700 mV).");
            }
            else if (batteryMillivolts < 3850)
            {
                Serial.println("Warning: battery low for firmware/database update operations (< 3850 mV).");
            }
            else
            {
                Serial.println("Battery level OK.");
            }
        }
        else
        {
            Serial.println("Unexpected payload length.");
        }
    }

    transport.disconnect();
}

void loop()
{
    delay(1000);
}
