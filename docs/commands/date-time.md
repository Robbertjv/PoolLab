# Date and Time Commands

## GET_TIMEZONE
- Command ID: `0x0A`
- Response type: `TYPE_READMISO (0x42)`

## SET_EPOCH_TIME
- Command ID: `0x13`
- Response type: `TYPE_SIMPLE (0x40)`

## SET_TIMEZONE
- Command ID: `0x14`
- Response type: `TYPE_SIMPLE (0x40)`

## Public API
```cpp
char timezone[97] = {0};
pool.getTimezone(timezone, sizeof(timezone));
pool.setEpochTime(epochSeconds);
pool.setTimezone("Europe/Amsterdam");
```

## Parser
- `DateTimeParser`

## Command
- `DateTimeCommand`
