#include "mx25328_frame.h"
#include "mx25328_protocol.h"
#include <cmath>
#include <stdexcept>

using namespace MX25328;

bool MX25328Frame::isFrameStart(quint8 byte)
{
    return ((byte >> 4) == 0x01);
}

double MX25328Frame::decodeDigit(quint8 msb, quint8 lsb)
{
    const quint8 bits = ((msb & 0x07) << 4) | (lsb & 0x0F);

    static constexpr quint8 table[12] = {
        0b1111101, 0b0000101, 0b1011011, 0b0011111,
        0b0100111, 0b0111110, 0b1111110, 0b0010101,
        0b1111111, 0b0111111, 0b0000000, 0b1101000
    };

    for (int i = 0; i < 12; ++i) {
        if (table[i] == bits) {
            if (i == 10) return 0.0;
            if (i == 11) return INFINITY;
            return i;
        }
    }

    throw std::runtime_error("Invalid digit encoding");
}

MX25328Frame::MX25328Frame(const QByteArray& f)
{
    if (f.size() != FrameLength)
        throw std::runtime_error("Invalid frame length");

    auto B = [&](ByteIndex i) {
        return static_cast<quint8>(f[static_cast<int>(i)]);
    };

    // Sign and decimal markers (Ruby reference)
    const bool negative = (B(ByteIndex::Digit1MSB) & quint8(DigitFlag::Negative)) != 0;
    const bool d100 = (B(ByteIndex::Digit2MSB) & quint8(DigitFlag::Decimal)) != 0;
    const bool d10  = (B(ByteIndex::Digit3MSB) & quint8(DigitFlag::Decimal)) != 0;
    const bool d1   = (B(ByteIndex::Digit4MSB) & quint8(DigitFlag::Decimal)) != 0;

    double raw =
        decodeDigit(B(ByteIndex::Digit1MSB), B(ByteIndex::Digit1LSB)) * 1000
        + decodeDigit(B(ByteIndex::Digit2MSB), B(ByteIndex::Digit2LSB)) * 100
        + decodeDigit(B(ByteIndex::Digit3MSB), B(ByteIndex::Digit3LSB)) * 10
        + decodeDigit(B(ByteIndex::Digit4MSB), B(ByteIndex::Digit4LSB));

    if (negative) raw *= -1.0;
    if (d100) raw /= 1000.0;
    else if (d10) raw /= 100.0;
    else if (d1) raw /= 10.0;

    m_value = raw;

    // Special mV indicator (Ruby: byte 13, bit 0x04) also implies milli scaling.
    const bool isMilliVolt = (B(ByteIndex::Unit3) & quint8(Unit3Flag::MilliVolt)) != 0;

    // Engineering prefix scaling (Ruby logic)
    if (B(ByteIndex::Prefix1) & quint8(Prefix1Flag::Nano))             m_value /= 1e9;
    else if (B(ByteIndex::Prefix1) & quint8(Prefix1Flag::Micro))       m_value /= 1e6;
    else if ((B(ByteIndex::Prefix2) & quint8(Prefix2Flag::Milli)) || isMilliVolt) m_value /= 1e3;
    else if (B(ByteIndex::Prefix1) & quint8(Prefix1Flag::Kilo))        m_value *= 1e3;
    else if (B(ByteIndex::Prefix2) & quint8(Prefix2Flag::Mega))        m_value *= 1e6;

    // Unit detection (Ruby: Volt if Unit2 Volt OR mV flag)
    if (B(ByteIndex::Unit1) & quint8(Unit1Flag::Ohm))                        m_unit = "Ω";
    else if (B(ByteIndex::Unit2) & quint8(Unit2Flag::Amp))                   m_unit = "A";
    else if ((B(ByteIndex::Unit2) & quint8(Unit2Flag::Volt)) || isMilliVolt) m_unit = "V";
    else if (B(ByteIndex::Unit2) & quint8(Unit2Flag::Hertz))                 m_unit = "Hz";
    else if (B(ByteIndex::Unit3) & quint8(Unit3Flag::Celsius))               m_unit = "°C";
    else if (B(ByteIndex::Unit1) & quint8(Unit1Flag::Farad))                 m_unit = "F";
    else                                                                     m_unit.clear();
}

QString MX25328Frame::toCsv() const
{
    return QString("%1,%2").arg(m_value).arg(m_unit);
}
