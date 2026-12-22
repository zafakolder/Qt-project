#include "sqlstorage.h"
#include "logger.h"

#include <QSqlDatabase>
#include <QSqlQuery>
#include <QSqlError>
#include <QVariant>

SqlStorage::SqlStorage(const QString &databasePath)
{
    m_db = QSqlDatabase::addDatabase("QSQLITE");
    m_db.setDatabaseName(databasePath);

    if (!m_db.open()) {
        m_lastError = m_db.lastError().text();
        Logger::instance().error(QString("SQLite: не удалось открыть базу: %1")
                                 .arg(m_lastError));
        return;
    }
    createTables();
}

void SqlStorage::createTables()
{
    QSqlQuery query(m_db);
    query.exec("CREATE TABLE IF NOT EXISTS columns ("
               "id INTEGER PRIMARY KEY AUTOINCREMENT, "
               "position INTEGER NOT NULL, "
               "title TEXT NOT NULL)");
    query.exec("CREATE TABLE IF NOT EXISTS cards ("
               "id INTEGER PRIMARY KEY AUTOINCREMENT, "
               "column_id INTEGER NOT NULL REFERENCES columns(id) ON DELETE CASCADE, "
               "position INTEGER NOT NULL, "
               "text TEXT NOT NULL)");
}

bool SqlStorage::saveBoard(const QVector<QPair<QString, QStringList>> &board)
{
    if (!m_db.isOpen())
        return false;

    m_db.transaction();

    QSqlQuery clear(m_db);
    clear.exec("DELETE FROM cards");
    clear.exec("DELETE FROM columns");

    QSqlQuery addColumn(m_db);
    addColumn.prepare("INSERT INTO columns (position, title) VALUES (?, ?)");

    QSqlQuery addCard(m_db);
    addCard.prepare("INSERT INTO cards (column_id, position, text) VALUES (?, ?, ?)");

    bool ok = true;
    for (int col = 0; col < board.size(); ++col) {
        addColumn.addBindValue(col);
        addColumn.addBindValue(board[col].first);
        if (!addColumn.exec()) {
            m_lastError = addColumn.lastError().text();
            ok = false;
            break;
        }

        const QVariant columnId = addColumn.lastInsertId();
        const QStringList &cards = board[col].second;

        for (int row = 0; row < cards.size(); ++row) {
            addCard.addBindValue(columnId);
            addCard.addBindValue(row);
            addCard.addBindValue(cards[row]);
            if (!addCard.exec()) {
                m_lastError = addCard.lastError().text();
                ok = false;
                break;
            }
        }
        if (!ok)
            break;
    }

    if (ok)
        m_db.commit();
    else {
        m_db.rollback();
        Logger::instance().error(QString("SQLite: сохранение не удалось: %1")
                                 .arg(m_lastError));
    }
    return ok;
}


QVector<QPair<QString, QStringList>> SqlStorage::loadBoard()
{
    QVector<QPair<QString, QStringList>> board;
    if (!m_db.isOpen())
        return board;

    QSqlQuery columnsQuery(m_db);
    columnsQuery.exec("SELECT id, title FROM columns ORDER BY position");

    QSqlQuery cardsQuery(m_db);
    cardsQuery.prepare("SELECT text FROM cards WHERE column_id = ? ORDER BY position");

    while (columnsQuery.next()) {
        const QVariant columnId = columnsQuery.value(0);
        const QString title = columnsQuery.value(1).toString();

        cardsQuery.addBindValue(columnId);
        cardsQuery.exec();

        QStringList cards;
        while (cardsQuery.next())
            cards << cardsQuery.value(0).toString();

        board.append(qMakePair(title, cards));
    }
    return board;
}
