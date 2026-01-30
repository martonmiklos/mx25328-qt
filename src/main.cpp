#include <QCoreApplication>
#include <QCommandLineParser>
#include <QDebug>

#include "mx25328_connection.h"

int main(int argc, char *argv[])
{
    QCoreApplication app(argc, argv);
    QCommandLineParser parser;
    parser.addHelpOption();
    parser.addPositionalArgument("port", "Serial port device (e.g. /dev/ttyUSB0)");
    parser.process(app);

    if (parser.positionalArguments().isEmpty()) {
        qCritical() << "Serial port required";
        return 1;
    }

    MX25328Connection meter(parser.positionalArguments().first());

    QObject::connect(&meter, &MX25328Connection::frameReceived,
                     [](const MX25328Frame& f){
                         qDebug().noquote() << f.toCsv();
                     });

    QObject::connect(&meter, &MX25328Connection::protocolError,
                     [](const QString& e){
                         qWarning() << "Protocol error:" << e;
                     });

    meter.start();
    return app.exec();
}
