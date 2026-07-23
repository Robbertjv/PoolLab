# PoolLab Library Architecture

## Goal

PoolLab is a standalone Arduino/ESP32 BLE library for the Water-i.d. PoolLab 2.0.
The library is reusable and intentionally contains no gateway-specific code.

## Layers

### 1. Public facade
- `PoolLab.h`
- `PoolLab.cpp`

This is the only public high-level API intended for application code.

Examples of public functionality:
- begin / end
- scan / connect / disconnect
- getBatteryVoltage
- getQuickInfo
- getMeasurementsBlock
- downloadMeasurements
- clearMeasurements
- getSourcesBlock
- downloadSources
- clearSources / addSource / flushUserData
- getTimezone / setTimezone / setEpochTime

### 2. BLE transport
- `poollab/transport/PoolLabBLETransport.*`

Responsible for:
- scanning
- connecting
- characteristic discovery
- notification reception
- MISO_CMD reading
- MOSI_CMD writing

It knows nothing about PoolLab commands.

### 3. Protocol layer
- `poollab/protocol/PoolLabProtocol.*`
- `poollab/protocol/PoolLabCommandDef.h`
- `poollab/protocol/PoolLabResponse.h`
- `poollab/protocol/PoolLabTrace.h`

Responsible for:
- command/response transactions
- interpreting MISO_SIG notifications
- status code validation
- response-type validation
- payload-length validation
- optional protocol trace logging

### 4. Command layer
- `poollab/commands/BatteryCommand.*`
- `poollab/commands/ClearMeasurementsCommand.*`
- `poollab/commands/DateTimeCommand.*`
- `poollab/commands/MeasurementsCommand.*`
- `poollab/commands/QuickInfoCommand.*`
- `poollab/commands/SourcesCommand.*`

Each command class:
- builds a request
- invokes the protocol layer
- validates the expected response
- returns typed results or protocol errors

### 5. Parser layer
- `poollab/parsers/*.h`
- `poollab/parsers/*.cpp`

Responsible only for turning byte streams into typed models.

Current parser coverage includes:
- Quick Info
- measurements
- sources
- date/time helpers
- parameter lookup support

### 6. Models
- `poollab/models/*.h`

Typed data structures exposed by the library.

Examples:
- `PoolLabQuickInfo`
- `PoolLabMeasurement`
- `PoolLabMeasurementInfo`
- `PoolLabSource`
- `PoolLabParameter`
- `PoolLabSettings`
- `PoolLabStatus`

### 7. Parameter metadata
- `poollab/parameters/*.h`
- `poollab/parameters/*.cpp`

Static registry derived from the official PoolLab parameter dataset.

## Quick Info discrepancy handling

The official BLE API documentation is the primary specification.
However, previous implementation work showed that the Quick Info payload layout is slightly ambiguous in practice.

The library therefore preserves:
- documented interpretation
- observed device behavior
- raw payload bytes

The implementation follows verified device behavior where documentation and observed payloads differ.

## Additional observed protocol behavior

The library may also preserve command-specific compatibility behavior when real devices differ from the official documentation.

Example:
- `CLEAR_MEASUREMENTS` is documented as returning `TYPE_SIMPLE`
- observed hardware may return a compatible zero-filled `TYPE_EXTENDED` response instead

Such cases should be:
1. documented
2. isolated to the affected command behavior
3. kept out of unrelated protocol paths

## Public usage pattern

```cpp
PoolLab pool;
pool.begin();
pool.scan();
pool.connect();

uint32_t batteryMillivolts = 0;
pool.getBatteryVoltage(batteryMillivolts);

PoolLabQuickInfo info;
pool.getQuickInfo(info);

pool.disconnect();
