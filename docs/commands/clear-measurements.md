# CLEAR_MEASUREMENTS

- Command ID: `0x22`
- Documented response type: `TYPE_SIMPLE (0x40)`
- Observed compatible response type: `TYPE_EXTENDED (0x41)` with 6 zero bytes

## Purpose
Deletes all stored measurements from the PoolLab device.

## Public API
```cpp
PoolLabError error = pool.clearMeasurements();
```

## Command
- `ClearMeasurementsCommand`
