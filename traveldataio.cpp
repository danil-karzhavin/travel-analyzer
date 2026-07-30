#include "traveldataio.h"
#include "monitoringconstants.h"

#include <QDateTime>
#include <QFile>
#include <QStringConverter>
#include <QStringList>
#include <QTextStream>

#include <stdexcept>

void TravelDataIO::read(const QString &fileName, TravelAnalyzer &analyzer) const
{
    QFile file(fileName);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        throw std::runtime_error(
            QString("Невозможно открыть файл %1, ошибка: %2")
                .arg(fileName, file.errorString())
                .toStdString());
    }

    QTextStream input(&file);
    input.setEncoding(QStringConverter::Utf8);

    qsizetype lineNumber = 0;
    while (!input.atEnd()) {
        const QString line = input.readLine();
        lineNumber++;

        if (line.trimmed().isEmpty()) continue;

        const QStringList fieldsInLine = line.split(u',');
        if (fieldsInLine.size() != 3) {
            throw std::runtime_error(
                QStringLiteral("Ошибка чтения CSV файла %1 в строке: %2")
                    .arg(fileName)
                    .arg(lineNumber)
                    .toStdString());
        }

        QString dateTimeText = fieldsInLine[0];
        dateTimeText.remove(u'"');
        if (lineNumber == 1 && dateTimeText == QStringLiteral("DateTime")) {
            continue;
        }

        const QDateTime dateTime = QDateTime::fromString(dateTimeText,
                                                         QStringLiteral("yyyy-MM-dd HH:mm:ss"));
        if (!dateTime.isValid()) {
            throw std::runtime_error(
                QStringLiteral("Неверный формат даты и времени CSV файла %1 в строке: %2")
                    .arg(fileName)
                    .arg(lineNumber)
                    .toStdString());
        }

        const QString deviceId = fieldsInLine[1];
        bool speedValid = false;
        const double speed = fieldsInLine[2].toDouble(&speedValid);

        if (deviceId.isEmpty() || !speedValid) {
            throw std::runtime_error(
                QStringLiteral("Ошибка в строке %1, файла %2")
                    .arg(lineNumber)
                    .arg(fileName)
                    .toStdString());
        }

        const int time = dateTime.time().msecsSinceStartOfDay() / 1000;
        analyzer.addEvent(deviceId, time, speed == 0.0);
    }
}

void TravelDataIO::write(const QString &fileName,
                    const QVector<TravelAnalyzer::Device> &devices) const
{
    QFile file(fileName);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        throw std::runtime_error(
            QStringLiteral("Невозможно открыть файл %1, ошибка: %2")
                .arg(fileName, file.errorString())
                .toStdString());
    }

    QTextStream output(&file);
    output << "-----\n";

    for (const TravelAnalyzer::Device &device : devices) {

        output << "id: " << device.id << '\n'
                << "время в пути: "
                << QString::number((MonitoringConstants::kDaySeconds - device.parkingSeconds)/ 3600.0, 'f', 1)
                << "h\n"
                << "время стоянки: "
                << QString::number(device.parkingSeconds / 3600.0, 'f', 1) << "h\n"
                << "-----\n";
    }
}
