#pragma once

#include <QString>
#include <QStringList>
#include <QVector>
#include <QPair>

#include <QSqlDatabase>

/**
 * @class SqlStorage
 * @brief Хранение доски в базе SQLite (п. 16 чек-листа).
 *
 * Схема простая: таблица columns (заголовок и позиция) и таблица cards
 * (текст, ссылка на колонку и позиция). Сохранение заменяет всё
 * содержимое на актуальное состояние доски — транзакцией.
 */
class SqlStorage
{
public:
    explicit SqlStorage(const QString &databasePath);

    /** Записывает доску целиком: пары «заголовок колонки — карточки». */
    bool saveBoard(const QVector<QPair<QString, QStringList>> &board);

    /** Читает доску; пустой результат означает, что база ещё пуста. */
    QVector<QPair<QString, QStringList>> loadBoard();

    QString lastError() const { return m_lastError; }

private:
    void createTables();

    QSqlDatabase m_db;
    QString m_lastError;
};
