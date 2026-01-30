#pragma once
#include <QtGlobal>

namespace MX25328
{
    constexpr int FrameLength = 14;

    enum class ByteIndex : quint8 {
        Start = 0,
        Digit1MSB = 1, Digit1LSB = 2,
        Digit2MSB = 3, Digit2LSB = 4,
        Digit3MSB = 5, Digit3LSB = 6,
        Digit4MSB = 7, Digit4LSB = 8,
        Prefix1 = 9,
        Prefix2 = 10,
        Unit1 = 11,
        Unit2 = 12,
        Unit3 = 13
    };

    // Digit-related flags are located on the MSB bytes of each digit.
    enum class DigitFlag : quint8 {
        Decimal  = 0x08,
        Negative = 0x08
    };

    // Prefix flags are split across Prefix1/Prefix2 bytes.
    enum class Prefix1Flag : quint8 {
        Kilo  = 0x02,
        Nano  = 0x04,
        Micro = 0x08
    };

    enum class Prefix2Flag : quint8 {
        Mega  = 0x02,
        Milli = 0x08
    };

    // Unit flags are split across Unit1/Unit2/Unit3 bytes.
    enum class Unit1Flag : quint8 {
        Ohm   = 0x04,
        Farad = 0x08
    };

    enum class Unit2Flag : quint8 {
        Hertz = 0x02,
        Volt  = 0x04,
        Amp   = 0x08
    };

    enum class Unit3Flag : quint8 {
        Celsius   = 0x02,
        MilliVolt = 0x04   // Special mV indicator (also implies milli scaling)
    };
}
