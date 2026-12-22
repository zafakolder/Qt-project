#include "logger.h"
#include "platformservices.h"

#include <QFile>
#include <QDateTime>
#include <QTextStream>

Logger &Logger::instance()
{
    static Logger logger;
    return logger;
}

Logger::Logger()
{
    // Файл лежит рядом с данными приложения (путь зависит от ОС)
    QFile file(PlatformServices::instance().logFilePath());
    if (!file.exists())
        file.open(QIODevice::WriteOnly);
}

void Logger::info(const QString &message)  { write("INFO",  message); }
void Logger::warn(const QString &message)  { write("WARN",  message); }
void Logger::error(const QString &message) { write("ERROR", message); }

void Logger::write(const QString &level, const QString &message)
{
    QMutexLocker locker(&m_mutex);

    QFile file(PlatformServices::instance().logFilePath());
    if (!file.open(QIODevice::WriteOnly | QIODevice::Append | QIODevice::Text))
        return;

    QTextStream out(&file);
    out << QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss")
        << " [" << level << "] " << message << "\n";
}
