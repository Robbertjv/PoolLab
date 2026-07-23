# GET_MEASUREMENTS

- Command ID: `0x21`
- Response type: `TYPE_READMISO (0x42)`
- Payload: variable, device returns requested byte count on success

## Purpose
Reads raw measurement records from device measurement memory.

## Record size
Each measurement record is 24 bytes.

## Public API
```cpp
pool.downloadMeasurementsFromDevice(callback, context);
```

or

```cpp
pool.getMeasurementsBlock(offset, size, buffer, capacity, outCount);
```

## Parser
- `MeasurementParser`

## Model
- `PoolLabMeasurement`
- `PoolLabMeasurementInfo`
