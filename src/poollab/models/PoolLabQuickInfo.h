#pragma once

#include <stddef.h>
#include <stdint.h>
#include <string.h>

namespace poollab
{

enum class PoolLabQuickInfoLayoutSource
{
    Documented,
    ObservedVerified
};

struct PoolLabQuickInfo
{
    static constexpr size_t kPayloadLength = 128;
    static constexpr size_t kSerialBufferLength = 17;
    static constexpr size_t kCloudAccountBufferLength = 65;

    bool valid = false;
    PoolLabQuickInfoLayoutSource layoutSource =
        PoolLabQuickInfoLayoutSource::ObservedVerified;

    uint16_t firmwareVersion = 0;
    uint8_t hardwareRevision = 0;
    uint8_t oemId = 0;
    uint32_t databaseVersion = 0;

    // Byte 8 is documented as NVM version in prototype notes.
    uint8_t nvmVersion = 0;

    // Byte 9 is preserved because the Quick Info layout around the serial field
    // was observed to be ambiguous in the official documentation.
    uint8_t reservedByte9 = 0;

    // Observed / verified serial location in prior prototype work:
    // offset 10, length 15, NUL-terminated locally.
    char serialNumber[kSerialBufferLength] = {0};

    uint8_t backlightLevel = 0;
    uint8_t liquidMeasurementMode = 0;
    uint8_t selectedT1 = 0;
    uint8_t selectedT2 = 0;
    uint8_t selectedT3 = 0;
    uint8_t timeFormat = 0;
    uint8_t dateFormat = 0;

    // Bytes 32..41 are preserved as currently unknown / not yet modeled.
    uint8_t unknownBytes32To41[10] = {0};

    uint8_t wifiValid = 0;
    uint8_t cloudValid = 0;
    char cloudAccount[kCloudAccountBufferLength] = {0};

    uint16_t measurementCount = 0;
    uint64_t timestamp = 0;
    uint16_t autoDimmingSeconds = 0;
    uint16_t autoOffSeconds = 0;

    uint8_t reservedBytes122To123[2] = {0};
    uint16_t sourceCount = 0;
    uint8_t reservedBytes126To127[2] = {0};

    uint8_t rawPayload[kPayloadLength] = {0};
    size_t rawPayloadLength = 0;

    void clear()
    {
        valid = false;
        layoutSource = PoolLabQuickInfoLayoutSource::ObservedVerified;

        firmwareVersion = 0;
        hardwareRevision = 0;
        oemId = 0;
        databaseVersion = 0;
        nvmVersion = 0;
        reservedByte9 = 0;

        memset(serialNumber, 0, sizeof(serialNumber));

        backlightLevel = 0;
        liquidMeasurementMode = 0;
        selectedT1 = 0;
        selectedT2 = 0;
        selectedT3 = 0;
        timeFormat = 0;
        dateFormat = 0;

        memset(unknownBytes32To41, 0, sizeof(unknownBytes32To41));

        wifiValid = 0;
        cloudValid = 0;
        memset(cloudAccount, 0, sizeof(cloudAccount));

        measurementCount = 0;
        timestamp = 0;
        autoDimmingSeconds = 0;
        autoOffSeconds = 0;

        memset(reservedBytes122To123, 0, sizeof(reservedBytes122To123));
        sourceCount = 0;
        memset(reservedBytes126To127, 0, sizeof(reservedBytes126To127));

        memset(rawPayload, 0, sizeof(rawPayload));
        rawPayloadLength = 0;
    }
};

} // namespace poollab
