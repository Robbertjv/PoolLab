#include <Arduino.h>

#include "poollab/PoolLabError.h"
#include "poollab/transport/PoolLabBLETransport.h"

using namespace poollab;

namespace
{

PoolLabBLETransport transport;

} // namespace

void setup()
{
    Serial.begin(115200);
    delay(1000);

    Serial.println();
    Serial.println("=== PoolLab Diagnostic: TransportDiagnostics ===");

    PoolLabBLETransportConfig config;
    config.targetDeviceName = "PoolLab2";
    config.scanDurationMs = 5000;
    config.connectTimeoutMs = 10000;
    config.notificationTimeoutMs = 5000;
    transport.setConfig(config);

    PoolLabError error = transport.begin();
    Serial.print("begin() -> ");
    Serial.println(toString(error));
    if (error != PoolLabError::Ok) return;

    error = transport.scanForDevice();
    Serial.print("scanForDevice() -> ");
    Serial.println(toString(error));
    if (error != PoolLabError::Ok) return;

    const PoolLabDiscoveredDevice &device = transport.getLastDiscoveredDevice();
    Serial.print("Name   : ");
    Serial.println(device.name);
    Serial.print("Address: ");
    Serial.println(device.address);
    Serial.print("RSSI   : ");
    Serial.println(device.rssi);

    error = transport.connect();
    Serial.print("connect() -> ");
    Serial.println(toString(error));

    if (error == PoolLabError::Ok)
    {
        transport.disconnect();
    }
}

void loop()
{
    delay(1000);
}
