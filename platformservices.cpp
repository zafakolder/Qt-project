#include "platformservices.h"

#include <QStandardPaths>
#include <QDir>
#include <QFile>
#include <QCoreApplication>
#include <QSysInfo>

PlatformServices &PlatformServices::instance()
{
    static PlatformServices services;
    return services;
}

PlatformServices::PlatformServices()
{
    const QString base = QStandardPaths::writableLocation(
        QStandardPaths::AppDataLocation);
    QDir().mkpath(base);
}

QString PlatformServices::dataDirPath() const
{
    return QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
}

QString PlatformServices::logFilePath() const
{
    return dataDirPath() + "/app.log";
}

QString PlatformServices::osName() const
{
#ifdef Q_OS_WIN
    return "Windows";
#elif defined(Q_OS_LINUX)
    return "Linux";
#else
    return QSysInfo::productType();
#endif
}
