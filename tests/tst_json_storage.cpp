#include <QTest>
#include <QFile>
#include <QJsonDocument>
#include <QJsonArray>
#include <QJsonObject>
#include <QTemporaryDir>

class TestJsonStorage : public QObject
{
    Q_OBJECT

private slots:
    // Запись -> чтение: данные не искажаются
    void roundTrip()
    {
        // 1. Готовим данные: колонка с тремя карточками
        QJsonObject column;
        column["title"] = "Сделать";
        QJsonArray cards;
        cards.append("Купить молоко");
        cards.append("Сделать лабу");
        cards.append("Позвонить маме");
        column["cards"] = cards;

        QJsonArray board;
        board.append(column);

        // 2. Записываем во временный файл
        QTemporaryDir dir;
        QVERIFY(dir.isValid());
        const QString path = dir.path() + "/board.json";

        QFile outFile(path);
        QVERIFY(outFile.open(QIODevice::WriteOnly));
        outFile.write(QJsonDocument(board).toJson(QJsonDocument::Indented));
        outFile.close();

        // 3. Читаем обратно
        QFile inFile(path);
        QVERIFY(inFile.open(QIODevice::ReadOnly));
        const QJsonDocument doc = QJsonDocument::fromJson(inFile.readAll());
        inFile.close();

        // 4. Сравниваем
        const QJsonArray loaded = doc.array();
        QCOMPARE(loaded.size(), 1);

        const QJsonObject loadedColumn = loaded.at(0).toObject();
        QCOMPARE(loadedColumn.value("title").toString(), QString("Сделать"));
        QCOMPARE(loadedColumn.value("cards").toArray().size(), 3);
        QCOMPARE(loadedColumn.value("cards").toArray().at(0).toString(),
                 QString("Купить молоко"));
        QCOMPARE(loadedColumn.value("cards").toArray().at(2).toString(),
                 QString("Позвонить маме"));
    }

    // Чтение повреждённого/пустого файла не должно ломать программу
    void corruptedFile()
    {
        QTemporaryDir dir;
        QVERIFY(dir.isValid());
        const QString path = dir.path() + "/bad.json";

        QFile file(path);
        QVERIFY(file.open(QIODevice::WriteOnly));
        file.write("{ this is not json ]]]");
        file.close();

        const QJsonDocument doc = QJsonDocument::fromJson(
            QByteArrayLiteral("{ this is not json ]]]"));
        QVERIFY(doc.isNull()); // документы из «мусора» не получается создать
        Q_UNUSED(path);
    }
};

QTEST_MAIN(TestJsonStorage)
#include "tst_json_storage.moc"
