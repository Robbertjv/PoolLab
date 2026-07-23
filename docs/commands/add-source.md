# ADD_SOURCE

- Command ID: `0x0E`
- Response type: `TYPE_SIMPLE (0x40)`

## Purpose
Adds a single source record to the PoolLab device user data area.

## Public API
```cpp
PoolLabError error = pool.addSource(sourceIndex, sourceName, sourceUuid);
