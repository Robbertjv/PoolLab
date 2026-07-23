#pragma once

#include <Arduino.h>
#include <Print.h>
#include <stddef.h>
#include <stdint.h>

#include "poollab/protocol/PoolLabCommandDef.h"
#include "poollab/protocol/PoolLabResponse.h"

namespace poollab
{

struct PoolLabTransactionTimings
{
    uint32_t commandWriteMs = 0;
    uint32_t notificationWaitMs = 0;
    uint32_t payloadReadMs = 0;
    uint32_t totalMs = 0;

    void clear()
    {
        commandWriteMs = 0;
        notificationWaitMs = 0;
        payloadReadMs = 0;
        totalMs = 0;
    }
};

class PoolLabTrace
{
public:
#if defined(POOLLAB_PROTOCOL_TRACE)

    static constexpr bool kEnabled = true;

    static void commandTx(
        Print &out,
        const PoolLabCommandDefinition &definition,
        const uint8_t *payload,
        size_t length
    )
    {
        out.print(F("TX "));
        printTimestamp(out, millis());
        out.println();

        out.print(F("Command : "));
        out.print(definition.name != nullptr ? definition.name : "UNKNOWN");
        out.print(F(" (0x"));
        printByteHex(out, definition.commandId);
        out.println(F(")"));

        out.print(F("Length  : "));
        out.println(length);

        printCompactHex(out, payload, length);
    }

    static void notificationRx(
        Print &out,
        const PoolLabMisoSignal &signal
    )
    {
        out.println(F("RX Notification"));

        out.print(F("Response Type : 0x"));
        printByteHex(out, signal.responseType);
        out.println();

        out.print(F("Status        : 0x"));
        printByteHex(out, signal.status);
        out.println();

        out.print(F("Length        : "));
        out.println(signal.payloadLength);

        if (signal.notificationLength > 0)
        {
            out.println(F("Raw Notification"));
            printHexAsciiDump(out, signal.rawNotification, signal.notificationLength);
        }
    }

    static void responseRx(
        Print &out,
        const uint8_t *payload,
        size_t length
    )
    {
        out.println(F("RX Payload"));
        printHexAsciiDump(out, payload, length);
    }

    static void protocolError(
        Print &out,
        const PoolLabCommandDefinition &definition,
        const char *reason,
        uint32_t expectedValue,
        uint32_t actualValue
    )
    {
        out.println(F("Protocol Error"));

        out.print(F("Command  : "));
        out.println(definition.name != nullptr ? definition.name : "UNKNOWN");

        out.print(F("Reason   : "));
        out.println(reason != nullptr ? reason : "");

        out.print(F("Expected : "));
        out.println(expectedValue);

        out.print(F("Actual   : "));
        out.println(actualValue);
    }

    static void transactionStatistics(
        Print &out,
        const PoolLabTransactionTimings &timings
    )
    {
        out.println(F("Transaction Statistics"));

        out.print(F("Command Write     : "));
        out.print(timings.commandWriteMs);
        out.println(F(" ms"));

        out.print(F("Notification Wait : "));
        out.print(timings.notificationWaitMs);
        out.println(F(" ms"));

        out.print(F("Payload Read      : "));
        out.print(timings.payloadReadMs);
        out.println(F(" ms"));

        out.print(F("Total             : "));
        out.print(timings.totalMs);
        out.println(F(" ms"));
    }

#else

    static constexpr bool kEnabled = false;

    static void commandTx(Print &, const PoolLabCommandDefinition &, const uint8_t *, size_t) {}
    static void notificationRx(Print &, const PoolLabMisoSignal &) {}
    static void responseRx(Print &, const uint8_t *, size_t) {}
    static void protocolError(Print &, const PoolLabCommandDefinition &, const char *, uint32_t, uint32_t) {}
    static void transactionStatistics(Print &, const PoolLabTransactionTimings &) {}

#endif

private:
#if defined(POOLLAB_PROTOCOL_TRACE)

    static void printTimestamp(Print &out, uint32_t millisValue)
    {
        const uint32_t totalSeconds = millisValue / 1000UL;
        const uint32_t hours = (totalSeconds / 3600UL) % 24UL;
        const uint32_t minutes = (totalSeconds / 60UL) % 60UL;
        const uint32_t seconds = totalSeconds % 60UL;
        const uint32_t milliseconds = millisValue % 1000UL;

        printTwoDigits(out, hours);
        out.print(':');
        printTwoDigits(out, minutes);
        out.print(':');
        printTwoDigits(out, seconds);
        out.print('.');
        printThreeDigits(out, milliseconds);
    }

    static void printTwoDigits(Print &out, uint32_t value)
    {
        if (value < 10UL)
        {
            out.print('0');
        }
        out.print(value);
    }

    static void printThreeDigits(Print &out, uint32_t value)
    {
        if (value < 100UL)
        {
            out.print('0');
        }
        if (value < 10UL)
        {
            out.print('0');
        }
        out.print(value);
    }

    static void printByteHex(Print &out, uint8_t value)
    {
        const char *digits = "0123456789ABCDEF";
        out.print(digits[(value >> 4U) & 0x0FU]);
        out.print(digits[value & 0x0FU]);
    }

    static void printCompactHex(Print &out, const uint8_t *data, size_t length)
    {
        if (data == nullptr || length == 0)
        {
            out.println();
            return;
        }

        for (size_t i = 0; i < length; ++i)
        {
            printByteHex(out, data[i]);
            if ((i + 1U) < length)
            {
                out.print(' ');
            }
        }

        out.println();
    }

    static void printHexAsciiDump(Print &out, const uint8_t *data, size_t length)
    {
        if (data == nullptr || length == 0)
        {
            return;
        }

        for (size_t offset = 0; offset < length; offset += 16U)
        {
            const size_t lineLength =
                ((offset + 16U) <= length)
                    ? 16U
                    : (length - offset);

            printOffsetHex(out, offset);
            out.print(F("  "));

            for (size_t i = 0; i < 16U; ++i)
            {
                if (i < lineLength)
                {
                    printByteHex(out, data[offset + i]);
                }
                else
                {
                    out.print(F("  "));
                }

                if (i < 15U)
                {
                    out.print(' ');
                }
            }

            out.print(F("  "));

            for (size_t i = 0; i < lineLength; ++i)
            {
                const uint8_t c = data[offset + i];
                out.print(isPrintable(c) ? static_cast<char>(c) : '.');
            }

            out.println();
        }
    }

    static void printOffsetHex(Print &out, size_t offset)
    {
        const uint32_t value = static_cast<uint32_t>(offset & 0xFFFFU);
        const char *digits = "0123456789ABCDEF";
        out.print(digits[(value >> 12U) & 0x0FU]);
        out.print(digits[(value >> 8U) & 0x0FU]);
        out.print(digits[(value >> 4U) & 0x0FU]);
        out.print(digits[value & 0x0FU]);
    }

    static bool isPrintable(uint8_t value)
    {
        return (value >= 32U && value <= 126U);
    }

#endif
};

} // namespace poollab
