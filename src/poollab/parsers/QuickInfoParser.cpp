#include "poollab/parsers/QuickInfoParser.h"

#include <string.h>

namespace poollab
{

PoolLabError QuickInfoParser::parse(
    const uint8_t *payload,
    size_t length,
    PoolLabQuickInfo &outInfo
)
{
    outInfo.clear();

    if (payload == nullptr)
    {
        return PoolLabError::ParseError;
    }

    if (length != kPayloadLength)
    {
        return PoolLabError::InvalidLength;
    }

    memcpy(outInfo.rawPayload, payload, kPayloadLength);
    outInfo.rawPayloadLength = kPayloadLength;
    outInfo.layoutSource = PoolLabQuickInfoLayoutSource::ObservedVerified;

    outInfo.firmwareVersion =
        readUInt16LE(payload + quick_info_offsets::FirmwareVersion);

    outInfo.hardwareRevision =
        payload[quick_info_offsets::HardwareRevision];

    outInfo.oemId =
        payload[quick_info_offsets::OemId];

    outInfo.databaseVersion =
        readUInt32LE(payload + quick_info_offsets::DatabaseVersion);

    outInfo.nvmVersion =
        payload[quick_info_offsets::NvmVersion];

    outInfo.reservedByte9 =
        payload[quick_info_offsets::ReservedByte9];

    copyAsciiField(
        outInfo.serialNumber,
        sizeof(outInfo.serialNumber),
        payload + quick_info_offsets::SerialObserved,
        quick_info_offsets::SerialObservedLength
    );

    outInfo.backlightLevel =
        payload[quick_info_offsets::BacklightLevel];

    outInfo.liquidMeasurementMode =
        payload[quick_info_offsets::LiquidMeasurementMode];

    outInfo.selectedT1 =
        payload[quick_info_offsets::SelectedT1];

    outInfo.selectedT2 =
        payload[quick_info_offsets::SelectedT2];

    outInfo.selectedT3 =
        payload[quick_info_offsets::SelectedT3];

    outInfo.timeFormat =
        payload[quick_info_offsets::TimeFormat];

    outInfo.dateFormat =
        payload[quick_info_offsets::DateFormat];

    memcpy(
        outInfo.unknownBytes32To41,
        payload + quick_info_offsets::UnknownBytes32To41,
        sizeof(outInfo.unknownBytes32To41)
    );

    outInfo.wifiValid =
        payload[quick_info_offsets::WifiValid];

    outInfo.cloudValid =
        payload[quick_info_offsets::CloudValid];

    copyAsciiField(
        outInfo.cloudAccount,
        sizeof(outInfo.cloudAccount),
        payload + quick_info_offsets::CloudAccount,
        quick_info_offsets::CloudAccountLength
    );

    outInfo.measurementCount =
        readUInt16LE(payload + quick_info_offsets::MeasurementCount);

    outInfo.timestamp =
        readUInt64LE(payload + quick_info_offsets::Timestamp);

    outInfo.autoDimmingSeconds =
        readUInt16LE(payload + quick_info_offsets::AutoDimmingSeconds);

    outInfo.autoOffSeconds =
        readUInt16LE(payload + quick_info_offsets::AutoOffSeconds);

    memcpy(
        outInfo.reservedBytes122To123,
        payload + quick_info_offsets::ReservedBytes122To123,
        sizeof(outInfo.reservedBytes122To123)
    );

    outInfo.sourceCount =
        readUInt16LE(payload + quick_info_offsets::SourceCount);

    memcpy(
        outInfo.reservedBytes126To127,
        payload + quick_info_offsets::ReservedBytes126To127,
        sizeof(outInfo.reservedBytes126To127)
    );

    outInfo.valid = true;
    return PoolLabError::Ok;
}

uint16_t QuickInfoParser::readUInt16LE(const uint8_t *data)
{
    return static_cast<uint16_t>(data[0]) |
           (static_cast<uint16_t>(data[1]) << 8);
}

uint32_t QuickInfoParser::readUInt32LE(const uint8_t *data)
{
    return static_cast<uint32_t>(data[0]) |
           (static_cast<uint32_t>(data[1]) << 8) |
           (static_cast<uint32_t>(data[2]) << 16) |
           (static_cast<uint32_t>(data[3]) << 24);
}

uint64_t QuickInfoParser::readUInt64LE(const uint8_t *data)
{
    uint64_t value = 0;

    for (size_t i = 0; i < 8; ++i)
    {
        value |= (static_cast<uint64_t>(data[i]) << (8U * i));
    }

    return value;
}

void QuickInfoParser::copyAsciiField(
    char *destination,
    size_t destinationSize,
    const uint8_t *source,
    size_t sourceLength
)
{
    if (destination == nullptr || destinationSize == 0 || source == nullptr)
    {
        return;
    }

    memset(destination, 0, destinationSize);

    const size_t copyLength =
        (sourceLength < (destinationSize - 1))
            ? sourceLength
            : (destinationSize - 1);

    size_t writeIndex = 0;

    for (size_t i = 0; i < copyLength; ++i)
    {
        const uint8_t value = source[i];

        if (value == 0x00)
        {
            break;
        }

        destination[writeIndex++] =
            (value >= 32 && value <= 126)
                ? static_cast<char>(value)
                : '?';
    }

    destination[writeIndex] = '\0';
}

} // namespace poollab
