#include "travelanalyzer.h"

TravelAnalyzer::TravelAnalyzer()
    : m_buckets(MonitoringConstants::kDaySeconds)
{}

void TravelAnalyzer::addEvent(const QString &deviceId, int timeStamp, bool zeroSpeed)
{
    auto iterator = m_deviceIndexes.find(deviceId);
    qsizetype deviceIndex;

    if (iterator == m_deviceIndexes.cend()) {
        deviceIndex = m_devices.size();
        m_deviceIndexes.insert(deviceId, deviceIndex);
        m_devices.append(Device{deviceId});
    } else {
        deviceIndex = iterator.value();
    }

    m_buckets[timeStamp].append(Event{deviceIndex, zeroSpeed});
}

void TravelAnalyzer::analyze()
{
    for (int realTime = 0; realTime < MonitoringConstants::kDaySeconds; ++realTime) {

        for (const Event &event : m_buckets[realTime]) {
            Device &device = m_devices[event.deviceIndex];

            if (device.seen) {
                const int interval = realTime - device.lastTime;
                processInterval(device,
                                device.lastTime,
                                realTime,
                                device.lastZeroSpeed
                                    || interval >= MonitoringConstants::kMinStopSeconds);
            } else {
                processInterval(device, 0, realTime, true);
                device.seen = true;
            }

            device.lastTime = realTime;
            device.lastZeroSpeed = event.zeroSpeed;
        }
    }

    for (Device &device : m_devices) {
        const int interval = MonitoringConstants::kDaySeconds - device.lastTime;
        processInterval(device,
                        device.lastTime,
                        MonitoringConstants::kDaySeconds,
                        device.lastZeroSpeed
                            || interval >= MonitoringConstants::kMinStopSeconds);

        if (device.stopStart != -1) {
            const int duration = MonitoringConstants::kDaySeconds - device.stopStart;
            if (duration >= MonitoringConstants::kMinStopSeconds) {
                device.parkingSeconds += duration;
            }
        }
    }
}

const QVector<TravelAnalyzer::Device> &TravelAnalyzer::devices() const
{
    return m_devices;
}

void TravelAnalyzer::processInterval(Device &device, int begin, int end, bool stopCandidate)
{
    if (begin >= end) return;

    if (stopCandidate) {
        if (device.stopStart == -1) {
            device.stopStart = begin;
        }
    }

    else if (device.stopStart != -1) {
        const int duration = begin - device.stopStart;
        if (duration >= MonitoringConstants::kMinStopSeconds) {
            device.parkingSeconds += duration;
        }
        device.stopStart = -1;
    }
}
