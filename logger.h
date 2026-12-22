#pragma once

#include <QString>
#include <QMutex>

/**
 * @class Logger
 * @brief Потокобезопасное логирование в файл app.log.
 *
 * Синглтон: один файл на всё приложение. Записывает время,
 * уровень (INFO/WARN/ERROR) и сообщение. Используется всеми
 * классами проекта для протоколирования действий пользователя.
 */
class Logger
{
public:
    static Logger &instance();

    Logger(const Logger &) = delete;
    Logger &operator=(const Logger &) = delete;

    void info(const QString &message);
    void warn(const QString &message);
    void error(const QString &message);

private:
    Logger();

    void write(const QString &level, const QString &message);

    QMutex m_mutex;   // защита файла при записи из разных потоков
};
