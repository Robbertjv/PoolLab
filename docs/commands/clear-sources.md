# CLEAR_SOURCES

- Command ID: `0x0D`
- Response type: `TYPE_SIMPLE (0x40)`

## Purpose
Deletes all stored sources from the PoolLab device.

## Public API
```cpp
PoolLabError error = pool.clearSources();
