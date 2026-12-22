#pragma once

#include <QObject>
#include <QVector>
#include <QPair>
#include <QStringList>
#include <QByteArray>
#include <QHash>
#include <QList>

class QTcpServer;
class QTcpSocket;

/**
 * @class SyncService
 * @brief Синхронизация доски по TCP (п. 20 чек-листа).
 *
 * Протокол: quint32 (длина JSON) + JSON-документ с массивом
 * [{"title": "...", "cards": [...]}, ...].
 * Клиент отправляет синхронно (waitFor...), сервер принимает
 * доску и сообщает о ней сигналом boardReceived().
 */
class SyncService : public QObject
{
    Q_OBJECT
public:
    explicit SyncService(QObject *parent = nullptr);
    ~SyncService() override;

    /** Открывает порт; при неудаче пишет причину в *error. */
    bool startServer(quint16 port, QString *error = nullptr);

    /** Закрывает сервер и все клиентские соединения. */
    void stopServer();

    /** Запущен ли сервер прямо сейчас. */
    bool isServerRunning() const;

    /** Синхронно отправляет доску на указанный сервер. */
    bool sendBoard(const QVector<QPair<QString, QStringList>> &board,
                   const QString &host, quint16 port,
                   QString *error = nullptr);

signals:
    /** Доска получена по сети (эмитит серверная сторона). */
    void boardReceived(const QVector<QPair<QString, QStringList>> &board);

private slots:
    void onNewConnection();
    void onReadyRead();
    void onClientDisconnected();

private:
    static QByteArray serializeBoard(
        const QVector<QPair<QString, QStringList>> &board);
    static QVector<QPair<QString, QStringList>> deserializeBoard(
        const QByteArray &json);

    QTcpServer *m_server = nullptr;
    QList<QTcpSocket *> m_clients;
    QHash<QTcpSocket *, quint32> m_expectedSize;   // размер текущего фрейма
    QHash<QTcpSocket *, QByteArray> m_buffers;     // накопленный JSON
};
