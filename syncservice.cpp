#include "syncservice.h"
#include "logger.h"

#include <QTcpServer>
#include <QTcpSocket>
#include <QDataStream>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>

SyncService::SyncService(QObject *parent) : QObject(parent) {}

SyncService::~SyncService()
{
    stopServer();
}

bool SyncService::startServer(quint16 port, QString *error)
{
    stopServer();

    m_server = new QTcpServer(this);
    connect(m_server, &QTcpServer::newConnection,
            this, &SyncService::onNewConnection);

    if (!m_server->listen(QHostAddress::Any, port)) {
        if (error)
            *error = QString("Не удалось открыть порт %1: %2")
                         .arg(port).arg(m_server->errorString());
        Logger::instance().warn(QString("Не удалось открыть порт %1: %2")
                                .arg(port).arg(m_server->errorString()));
        delete m_server;
        m_server = nullptr;
        return false;
    }

    Logger::instance().info(QString("Сервер запущен на порту %1").arg(port));
    return true;
}

void SyncService::stopServer()
{
    if (m_server) {
        m_server->close();
        delete m_server;
        m_server = nullptr;
    }
    for (QTcpSocket *client : m_clients) {
        client->disconnectFromHost();
        client->deleteLater();
    }
    m_clients.clear();
    m_expectedSize.clear();
    m_buffers.clear();
}

bool SyncService::isServerRunning() const
{
    return m_server && m_server->isListening();
}

bool SyncService::sendBoard(
        const QVector<QPair<QString, QStringList>> &board,
        const QString &host, quint16 port, QString *error)
{
    qDebug() << QTime::currentTime().toString("hh:mm:ss.zzz")
             << "клиент: подключаемся к" << host << port;

    QTcpSocket socket;
    socket.connectToHost(host, port);

    if (!socket.waitForConnected(3000)) {
        if (error)
            *error = QString("Не удалось подключиться к %1:%2 — %3")
                         .arg(host).arg(port).arg(socket.errorString());
        return false;
    }

    const QByteArray payload = serializeBoard(board);
    QByteArray block;
    QDataStream out(&block, QIODevice::WriteOnly);
    out.setVersion(QDataStream::Qt_6_5);
    out << static_cast<quint32>(payload.size());
    block.append(payload);

    socket.write(block);
    socket.flush();               // выталкиваем данные в сеть немедленно
    socket.disconnectFromHost();  // сначала данные, затем FIN — корректное закрытие
    if (socket.state() != QAbstractSocket::UnconnectedState)
        socket.waitForDisconnected(1000);

    qDebug() << QTime::currentTime().toString("hh:mm:ss.zzz")
             << "клиент: отправлено";

    Logger::instance().info(QString("Доска отправлена на %1:%2")
                            .arg(host).arg(port));
    return true;
}


// ---------- сервер ----------

void SyncService::onNewConnection()
{
    while (QTcpSocket *client = m_server->nextPendingConnection()) {
        connect(client, &QTcpSocket::disconnected,
                this, &SyncService::onClientDisconnected);
        connect(client, &QTcpSocket::readyRead,
                this, &SyncService::onReadyRead);
        m_clients.append(client);
        m_expectedSize[client] = 0;
        Logger::instance().info(QString("Клиент подключился: %1")
                                .arg(client->peerAddress().toString()));
    }
}

void SyncService::onReadyRead()
{
    auto *socket = qobject_cast<QTcpSocket *>(sender());
    if (!socket)
        return;

    QDataStream in(socket);
    in.setVersion(QDataStream::Qt_6_5);

    while (true) {
        if (m_expectedSize.value(socket) == 0) {
            if (socket->bytesAvailable() < static_cast<qint64>(sizeof(quint32)))
                return;
            quint32 size = 0;
            in >> size;
            m_expectedSize[socket] = size;
        }

        if (socket->bytesAvailable() < m_expectedSize.value(socket))
            return;                        // фрейм пришёл не целиком — ждём ещё

        m_buffers[socket] = socket->read(m_expectedSize.value(socket));
        m_expectedSize[socket] = 0;

        const QVector<QPair<QString, QStringList>> board =
            deserializeBoard(m_buffers.value(socket));
        if (!board.isEmpty())
            emit boardReceived(board);
        m_buffers[socket].clear();
    }
}

void SyncService::onClientDisconnected()
{
    auto *socket = qobject_cast<QTcpSocket *>(sender());
    if (!socket)
        return;

    m_clients.removeOne(socket);
    m_expectedSize.remove(socket);
    m_buffers.remove(socket);
    socket->deleteLater();
    Logger::instance().info("Клиент отключился");
}

// ---------- сериализация ----------

QByteArray SyncService::serializeBoard(
        const QVector<QPair<QString, QStringList>> &board)
{
    QJsonArray cols;
    for (const auto &column : board) {
        QJsonObject col;
        col["title"] = column.first;
        QJsonArray cards;
        for (const QString &card : column.second)
            cards.append(card);
        col["cards"] = cards;
        cols.append(col);
    }

    QJsonObject root;
    root["columns"] = cols;
    return QJsonDocument(root).toJson(QJsonDocument::Compact);
}

QVector<QPair<QString, QStringList>> SyncService::deserializeBoard(
        const QByteArray &json)
{
    QVector<QPair<QString, QStringList>> board;

    const QJsonDocument doc = QJsonDocument::fromJson(json);
    QJsonArray cols = doc.array();
    if (doc.isObject())
        cols = doc.object().value("columns").toArray();

    for (const QJsonValue &v : cols) {
        const QJsonObject o = v.toObject();

        QStringList cards;
        for (const QJsonValue &c : o.value("cards").toArray())
            cards << c.toString();

        board.append(qMakePair(o.value("title").toString(), cards));
    }
    return board;
}
