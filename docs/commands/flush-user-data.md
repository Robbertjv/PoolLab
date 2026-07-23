# FLUSH_USERDATA

- Command ID: `0x0F`
- Response type: `TYPE_SIMPLE (0x40)`

## Purpose
Commits pending user data changes to device storage.

## Public API
```cpp
PoolLabError error = pool.flushUserData();
