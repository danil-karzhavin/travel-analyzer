#pragma once

#include "travelanalyzer.h"

#include <QString>

class LogFile
{
public:
    void read(const QString &fileName, TravelAnalyzer &analyzer) const;

    void write(const QString &fileName, const QVector<TravelAnalyzer::Device> &devices) const;
};
