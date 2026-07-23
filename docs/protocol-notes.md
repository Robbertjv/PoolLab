# Protocol Notes

## Official source

Primary protocol reference:
- `PoolLab2_BLE_API_reference_20240130.pdf`

## Important observed behavior

### Quick Info layout

The Quick Info response payload length of 128 bytes was confirmed.
However, the exact field layout around the serial number is slightly ambiguous in the official documentation.

The library currently preserves this distinction:
- documented serial field area
- observed/verified serial location
- reserved/unknown bytes
- full raw payload dump for diagnostics

### Response types

The PoolLab protocol uses response types:
- `0x40` = TYPE_SIMPLE
- `0x41` = TYPE_EXTENDED
- `0x42` = TYPE_READMISO

These are protocol-level response types and must not be confused with command IDs.

### Measurement database

Measurements are 24-byte records.
The PoolLab device allows chunked reads up to 480 bytes per request.

### Source database

Sources are 60-byte records.
The PoolLab device allows chunked reads up to 480 bytes per request.

## Rule for implementation

When documentation and observed behavior differ:
1. document the documented interpretation
2. document the observed interpretation
3. keep raw bytes available when practical
4. implement verified real-device behavior
5. do not invent meanings for unknown bytes
