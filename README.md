# PoolLab

Standalone Arduino/ESP32 BLE library for the Water-i.d. PoolLab 2.0.

## Status

This library is intended for:
- Arduino framework
- PlatformIO
- ESP32

It is designed as a reusable core library only.
It does **not** include MQTT, web dashboards, WiFiManager, Home Assistant, or gateway-specific code.

## Architecture

The library is layered into:
- BLE transport
- protocol transaction handling
- command layer
- parser layer
- data models
- parameter registry
- public facade API

## Important protocol note

The official PoolLab BLE API documentation is the primary specification.
However, real-device testing showed that parts of the Quick Info payload layout are slightly ambiguous or differ from the documentation.

This library therefore distinguishes between:
- documented behavior
- observed device behavior
- verified implementation behavior

Unknown or reserved bytes are preserved where practical.

## Public API example

```cpp
#include <PoolLab.h>

using namespace poollab;

PoolLab pool;
PoolLabQuickInfo info;

void setup()
{
    Serial.begin(115200);

    if (pool.begin() != PoolLabError::Ok) return;
    if (pool.scan() != PoolLabError::Ok) return;
    if (pool.connect() != PoolLabError::Ok) return;
    if (pool.getQuickInfo(info) != PoolLabError::Ok) return;

    Serial.println(info.serialNumber);
}

void loop()
{
}
