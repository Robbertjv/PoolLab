#include "poollab/util/HexDump.h"

namespace poollab
{
namespace util
{

void HexDump::print(
    Print &out,
    const uint8_t *data,
    size_t length,
    size_t bytesPerLine
)
{
    if (data == nullptr || length == 0 || bytesPerLine == 0)
    {
        return;
    }

    for (size_t offset = 0; offset < length; offset += bytesPerLine)
    {
        const size_t lineLength =
            ((offset + bytesPerLine) <= length)
                ? bytesPerLine
                : (length - offset);

        printLine(
            out,
            offset,
            data + offset,
            lineLength,
            bytesPerLine
        );
    }
}

void HexDump::printLine(
    Print &out,
    size_t offset,
    const uint8_t *data,
    size_t length,
    size_t bytesPerLine
)
{
    if (data == nullptr || length == 0 || bytesPerLine == 0)
    {
        return;
    }

    printOffset(out, offset);
    out.print("  ");

    for (size_t i = 0; i < bytesPerLine; ++i)
    {
        if (i < length)
        {
            printByte(out, data[i]);
        }
        else
        {
            out.print("  ");
        }

        if (i + 1 < bytesPerLine)
        {
            out.print(' ');
        }
    }

    out.print("  ");

    for (size_t i = 0; i < length; ++i)
    {
        out.print(isPrintable(data[i]) ? static_cast<char>(data[i]) : '.');
    }

    out.println();
}

void HexDump::printCompact(
    Print &out,
    const uint8_t *data,
    size_t length
)
{
    if (data == nullptr || length == 0)
    {
        return;
    }

    for (size_t i = 0; i < length; ++i)
    {
        printByte(out, data[i]);

        if (i + 1 < length)
        {
            out.print(' ');
        }
    }

    out.println();
}

bool HexDump::isPrintable(uint8_t value)
{
    return (value >= 32U && value <= 126U);
}

void HexDump::printOffset(
    Print &out,
    size_t offset
)
{
    const uint32_t value = static_cast<uint32_t>(offset & 0xFFFFU);

    printNibble(out, static_cast<uint8_t>((value >> 12U) & 0x0FU));
    printNibble(out, static_cast<uint8_t>((value >> 8U) & 0x0FU));
    printNibble(out, static_cast<uint8_t>((value >> 4U) & 0x0FU));
    printNibble(out, static_cast<uint8_t>(value & 0x0FU));
}

void HexDump::printByte(
    Print &out,
    uint8_t value
)
{
    printNibble(out, static_cast<uint8_t>((value >> 4U) & 0x0FU));
    printNibble(out, static_cast<uint8_t>(value & 0x0FU));
}

void HexDump::printNibble(
    Print &out,
    uint8_t nibble
)
{
    nibble &= 0x0FU;

    if (nibble < 10U)
    {
        out.print(static_cast<char>('0' + nibble));
    }
    else
    {
        out.print(static_cast<char>('A' + (nibble - 10U)));
    }
}

} // namespace util
} // namespace poollab
