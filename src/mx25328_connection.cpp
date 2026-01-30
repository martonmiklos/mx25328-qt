#include "mx25328_connection.h"
#include "mx25328_protocol.h"
#include "mx25328_frame.h"

MX25328Connection::MX25328Connection(const QString& port, QObject* parent)
    : QObject(parent)
{
    m_port.setPortName(port);
    m_port.setBaudRate(2400);
    m_port.setDataBits(QSerialPort::Data8);
    m_port.setParity(QSerialPort::NoParity);
    m_port.setStopBits(QSerialPort::OneStop);
    m_port.setFlowControl(QSerialPort::NoFlowControl);

    connect(&m_port, &QSerialPort::readyRead,
            this, &MX25328Connection::onReadyRead);
}

void MX25328Connection::start()
{
    m_port.open(QIODevice::ReadOnly);
}

void MX25328Connection::stop()
{
    m_port.close();
}

void MX25328Connection::onReadyRead()
{
    m_buffer += m_port.readAll();

    while (m_buffer.size() >= MX25328::FrameLength) {
        if (!MX25328Frame::isFrameStart(static_cast<quint8>(m_buffer[0]))) {
            m_buffer.remove(0, 1);
            continue;
        }

        if (m_buffer.size() < MX25328::FrameLength)
            return;

        QByteArray frame = m_buffer.left(MX25328::FrameLength);
        m_buffer.remove(0, MX25328::FrameLength);

        try {
            emit frameReceived(MX25328Frame(frame));
        } catch (const std::exception& e) {
            emit protocolError(e.what());
        }
    }
}
