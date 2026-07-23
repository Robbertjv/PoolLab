#pragma once

#include <Arduino.h>
#include <stddef.h>
#include <stdint.h>

namespace poollab
{
namespace util
{

class HexDump
{
public:
    static void print(
        Print &out,
        const uint8_t *data,
        size_t length,
        size_t bytesPerLine = 16
    );

    static void printLine(
        Print &out,
        size_t offset,
        const uint8_t *data,
        size_t length,
        size_t bytesPerLine = 16
    );

    static void printCompact(
        Print &out,
        const uint8_t *data,
        size_t length
    );

    static bool isPrintable(uint8_t value);

private:
    static void printOffset(
        Print &out,
        size_t offset
    );

    static void printByte(
        Print &out,
        uint8_t value
    );

    static void printNibble(
        Print &out,
        uint8_t nibble
    );
};

} // namespace util
} // namespace poollab
