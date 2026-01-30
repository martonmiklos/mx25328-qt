#pragma once
#include <QByteArray>
#include <QString>

class MX25328Frame
{
public:
    explicit MX25328Frame(const QByteArray& frame);

    double value() const { return m_value; }
    QString unit() const { return m_unit; }

    QString toCsv() const;
    static bool isFrameStart(quint8 byte);

private:
    double m_value = 0.0;
    QString m_unit;

    static double decodeDigit(quint8 msb, quint8 lsb);
};
