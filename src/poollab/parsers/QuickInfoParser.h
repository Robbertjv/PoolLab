#pragma once

#include <stddef.h>
#include <stdint.h>

#include "poollab/PoolLabError.h"
#include "poollab/models/PoolLabQuickInfo.h"

namespace poollab
{
namespace quick_info_offsets
{

constexpr size_t FirmwareVersion = 0;
constexpr size_t HardwareRevision = 2;
constexpr size_t OemId = 3;
constexpr size_t DatabaseVersion = 4;
constexpr size_t NvmVersion = 8;
constexpr size_t ReservedByte9 = 9;

// Observed / verified offsets from prototype work.
constexpr size_t SerialObserved = 10;
constexpr size_t SerialObservedLength = 15;

// Documented serial location is preserved here for notes / diagnostics only.
constexpr size_t SerialDocumented = 9;
constexpr size_t SerialDocumentedLength = 16;

constexpr size_t BacklightLevel = 25;
constexpr size_t LiquidMeasurementMode = 26;
constexpr size_t SelectedT1 = 27;
constexpr size_t SelectedT2 = 28;
constexpr size_t SelectedT3 = 29;
constexpr size_t TimeFormat = 30;
constexpr size_t DateFormat = 31;
constexpr size_t UnknownBytes32To41 = 32;
constexpr size_t WifiValid = 42;
constexpr size_t CloudValid = 43;
constexpr size_t CloudAccount = 44;
constexpr size_t CloudAccountLength = 64;
constexpr size_t MeasurementCount = 108;
constexpr size_t Timestamp = 110;
constexpr size_t AutoDimmingSeconds = 118;
constexpr size_t AutoOffSeconds = 120;
constexpr size_t ReservedBytes122To123 = 122;
constexpr size_t SourceCount = 124;
constexpr size_t ReservedBytes126To127 = 126;

} // namespace quick_info_offsets

class QuickInfoParser
{
public:
    static constexpr size_t kPayloadLength = PoolLabQuickInfo::kPayloadLength;

    static PoolLabError parse(
        const uint8_t *payload,
        size_t length,
        PoolLabQuickInfo &outInfo
    );

private:
    static uint16_t readUInt16LE(const uint8_t *data);
    static uint32_t readUInt32LE(const uint8_t *data);
    static uint64_t readUInt64LE(const uint8_t *data);

    static void copyAsciiField(
        char *destination,
        size_t destinationSize,
        const uint8_t *source,
        size_t sourceLength
    );
};

} // namespace poollab
