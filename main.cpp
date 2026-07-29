#include <QCoreApplication>
#include <QDebug>
#include <QDir>
#include <QStringList>

#include "logfile.h"
#include "travelanalyzer.h"

#include <exception>

int main(int argc, char *argv[])
{
    QCoreApplication application(argc, argv);

    try {
        TravelAnalyzer analyzer;
        LogFile logFile;

        const QStringList arguments = application.arguments();
        const QDir projectDir(PROJECT_ROOT_PATH);

        const QString inputPath = arguments.value(1, projectDir.filePath("log.csv"));
        const QString outputPath = arguments.value(2, projectDir.filePath("output.txt"));

        logFile.read(inputPath, analyzer);
        analyzer.analyze();

        logFile.write(outputPath, analyzer.devices());

    } catch (const std::exception &error) {
        qCritical() << "Ошибка " << error.what();
        return 1;
    }

    return 0;
}
