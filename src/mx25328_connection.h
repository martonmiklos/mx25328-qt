#pragma once
#include <QObject>
#include <QSerialPort>
#include <QByteArray>

#include "mx25328_frame.h"

class MX25328Connection : public QObject
{
    Q_OBJECT
public:
    explicit MX25328Connection(const QString& port, QObject* parent = nullptr);
    void start();
    void stop();

signals:
    void frameReceived(const MX25328Frame& frame);
    void protocolError(const QString& error);

private slots:
    void onReadyRead();

private:
    QSerialPort m_port;
    QByteArray m_buffer;
};
