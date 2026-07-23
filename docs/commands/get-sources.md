# GET_SOURCES

- Command ID: `0x0C`
- Response type: `TYPE_READMISO (0x42)`
- Payload: variable, device returns requested byte count on success

## Purpose
Reads raw source records from device source memory.

## Record size
Each source record is 60 bytes:
- 24-byte source name
- 32-byte source UUID
- 4-byte source index

## Public API
```cpp
pool.downloadSourcesFromDevice(callback, context);
```

or

```cpp
pool.getSourcesBlock(offset, size, buffer, capacity, outCount);
```

## Parser
- `SourceParser`

## Model
- `PoolLabSource`
