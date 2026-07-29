#pragma once

#include "monitoringconstants.h"

#include <QHash>
#include <QString>
#include <QVector>

class TravelAnalyzer
{
public:
    struct Device {
        QString id;

        bool seen = false;

        int lastTime = 0;
        bool lastZeroSpeed = false;

        int stopStart = -1; // секунда, на которой началась возможная стоянка
        int parkingSeconds = 0;
    };

    TravelAnalyzer();

    void addEvent(const QString &id, int time, bool zeroSpeed);
    void analyze();

    const QVector<Device> &devices() const;

private:
    struct Event {
        qsizetype deviceIndex;
        bool zeroSpeed;
    };

    static void closeStopCandidate(Device &device, int end);
    static void processInterval(Device &device, int begin, int end, bool stopCandidate);

    QVector<QVector<Event>> m_buckets;
    QVector<Device> m_devices;
    QHash<QString, qsizetype> m_deviceIndexes;
};
