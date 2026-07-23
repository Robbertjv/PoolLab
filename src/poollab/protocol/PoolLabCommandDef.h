#pragma once

#include <stdint.h>

namespace poollab
{

constexpr uint16_t kPoolLabVariableLength = 0xFFFF;

constexpr uint8_t kPoolLabResponseTypeSimple = 0x40;
constexpr uint8_t kPoolLabResponseTypeExtended = 0x41;
constexpr uint8_t kPoolLabResponseTypeReadMiso = 0x42;
constexpr uint8_t kPoolLabAnyResponseType = 0xFF;

struct PoolLabCommandDefinition
{
    const char *name;
    uint8_t commandId;
    uint8_t expectedResponseType;
    uint16_t expectedPayloadLength;
    bool requireExactPayloadLength;

    constexpr PoolLabCommandDefinition(
        const char *name_ = "UNKNOWN",
        uint8_t commandId_ = 0,
        uint8_t expectedResponseType_ = kPoolLabAnyResponseType,
        uint16_t expectedPayloadLength_ = kPoolLabVariableLength,
        bool requireExactPayloadLength_ = false
    ) :
        name(name_),
        commandId(commandId_),
        expectedResponseType(expectedResponseType_),
        expectedPayloadLength(expectedPayloadLength_),
        requireExactPayloadLength(requireExactPayloadLength_)
    {
    }
};

namespace command_definitions
{

static constexpr PoolLabCommandDefinition GetBatteryVoltage = {
    "GET_BATTERY_VOLTAGE",
    0x03,
    kPoolLabResponseTypeExtended,
    6,
    true
};

static constexpr PoolLabCommandDefinition GetQuickInfo = {
    "GET_QUICK_INFO",
    0x04,
    kPoolLabResponseTypeReadMiso,
    128,
    true
};

static constexpr PoolLabCommandDefinition GetTimezone = {
    "GET_TIMEZONE",
    0x0A,
    kPoolLabResponseTypeReadMiso,
    kPoolLabVariableLength,
    false
};

static constexpr PoolLabCommandDefinition GetSources = {
    "GET_SOURCES",
    0x0C,
    kPoolLabResponseTypeReadMiso,
    kPoolLabVariableLength,
    false
};

static constexpr PoolLabCommandDefinition ClearSources = {
    "CLEAR_SOURCES",
    0x0D,
    kPoolLabResponseTypeSimple,
    0,
    true
};

static constexpr PoolLabCommandDefinition AddSource = {
    "ADD_SOURCE",
    0x0E,
    kPoolLabResponseTypeSimple,
    0,
    true
};

static constexpr PoolLabCommandDefinition FlushUserData = {
    "FLUSH_USERDATA",
    0x0F,
    kPoolLabResponseTypeSimple,
    0,
    true
};

static constexpr PoolLabCommandDefinition SetEpochTime = {
    "SET_EPOCH_TIME",
    0x13,
    kPoolLabResponseTypeSimple,
    0,
    true
};

static constexpr PoolLabCommandDefinition SetTimezone = {
    "SET_TIMEZONE",
    0x14,
    kPoolLabResponseTypeSimple,
    0,
    true
};

static constexpr PoolLabCommandDefinition GetMeasurements = {
    "GET_MEASUREMENTS",
    0x21,
    kPoolLabResponseTypeReadMiso,
    kPoolLabVariableLength,
    false
};

static constexpr PoolLabCommandDefinition ClearMeasurements = {
    "CLEAR_MEASUREMENTS",
    0x22,
    kPoolLabResponseTypeSimple,
    0,
    true
};

} // namespace command_definitions

} // namespace poollab
