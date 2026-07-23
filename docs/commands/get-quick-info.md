# GET_QUICK_INFO

- Command ID: `0x04`
- Response type: `TYPE_READMISO (0x42)`
- Payload length: `128`

## Purpose
Returns a compact snapshot of device identity and configuration.

## Important note
The Quick Info payload is known to contain ambiguities around the documented field layout.
The implementation preserves raw payload data and follows observed verified behavior where necessary.

## Public API
```cpp
PoolLabQuickInfo info;
PoolLabError error = pool.getQuickInfo(info);
```

## Parser
- `QuickInfoParser`

## Model
- `PoolLabQuickInfo`
