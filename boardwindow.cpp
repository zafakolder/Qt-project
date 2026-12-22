#include "boardwindow.h"
#include "columnwidget.h"
#include "boardmodel.h"
#include "boardfilterproxy.h"
#include "logger.h"
#include "platformservices.h"
#include "sqlstorage.h"
#include "syncservice.h"

#include <QAction>
#include <QCoreApplication>
#include <QCloseEvent>
#include <QFileDialog>
#include <QFrame>
#include <QHBoxLayout>
#include <QInputDialog>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QKeySequence>
#include <QLabel>
#include <QLineEdit>
#include <QMenu>
#include <QMenuBar>
#include <QMessageBox>
#include <QPushButton>
#include <QScrollArea>
#include <QSizePolicy>
#include <QStatusBar>
#include <QTimer>
#include <QToolBar>
#include <QVBoxLayout>

#include <algorithm>

namespace {

constexpr int WINDOW_WIDTH        = 1200;
constexpr int WINDOW_HEIGHT       = 700;
constexpr int HEADER_HEIGHT       = 48;
constexpr int BOARD_MARGIN        = 16;
constexpr int BOARD_SPACING       = 12;
constexpr int AUTO_SAVE_INTERVAL_MS = 30000;
const char *BOARD_FILE_NAME = "board.json";

} // namespace

BoardWindow::BoardWindow(QWidget *parent)
    : QMainWindow(parent)
{
    setWindowTitle("MiniTrello");
    resize(WINDOW_WIDTH, WINDOW_HEIGHT);

    // Интерфейс собираем ДО колонок: addColumn() и load() вызывают
    // updateStatusText(), который пишет в статус-бар.
    createActions();
    createMenus();
    createToolBar();
    createStatusBar();

    auto *central = new QWidget;
    central->setObjectName("board");
    setCentralWidget(central);

    auto *vbox = new QVBoxLayout(central);
    vbox->setContentsMargins(0, 0, 0, 0);
    vbox->setSpacing(0);

    auto *header = new QWidget;
    header->setObjectName("boardHeader");
    header->setFixedHeight(HEADER_HEIGHT);
    auto *headerLayout = new QHBoxLayout(header);
    headerLayout->setContentsMargins(16, 0, 16, 0);
    auto *title = new QLabel("MiniTrello");
    title->setObjectName("boardTitle");
    headerLayout->addWidget(title);
    headerLayout->addStretch();
    vbox->addWidget(header);

    auto *scroll = new QScrollArea;
    scroll->setWidgetResizable(true);
    scroll->setFrameShape(QFrame::NoFrame);

    auto *board = new QWidget;
    m_columnsLayout = new QHBoxLayout(board);
    m_columnsLayout->setContentsMargins(BOARD_MARGIN, BOARD_MARGIN,
                                        BOARD_MARGIN, BOARD_MARGIN);
    m_columnsLayout->setSpacing(BOARD_SPACING);

    for (const QString &t : {"Сделать", "В работе", "Готово"})
        addColumn(t);

    addColumnButtonToLayout();

    scroll->setWidget(board);
    vbox->addWidget(scroll);

    // Автосохранение по таймеру.
    m_autoSaveTimer = new QTimer(this);
    m_autoSaveTimer->setInterval(AUTO_SAVE_INTERVAL_MS);
    connect(m_autoSaveTimer, &QTimer::timeout, this, &BoardWindow::save);
    m_autoSaveTimer->start();

    // Хранилище и сетевая синхронизация.
    m_storage = new SqlStorage(PlatformServices::instance().dataDirPath()
                               + "/board.db");

    m_sync = new SyncService(this);
    connect(m_sync, &SyncService::boardReceived, this,
            [this](const QVector<QPair<QString, QStringList>> &board) {
                rebuildBoard(board);
                save();
                Logger::instance().info("Синхронизация: доска обновлена из сети");
            });

    load();
    Logger::instance().info("Приложение запущено. Каталог данных: "
        + PlatformServices::instance().dataDirPath());
}

void BoardWindow::closeEvent(QCloseEvent *event)
{
    save();
    event->accept();
}

// ---------- Создание интерфейса ----------

void BoardWindow::createActions()
{
    m_actNewList = new QAction("Новый список", this);
    m_actNewList->setShortcut(QKeySequence("Ctrl+N"));
    connect(m_actNewList, &QAction::triggered,
            this, &BoardWindow::onAddColumnClicked);

    m_actSave = new QAction("Сохранить", this);
    m_actSave->setShortcut(QKeySequence("Ctrl+S"));
    connect(m_actSave, &QAction::triggered, this, &BoardWindow::save);

    m_actExport = new QAction("Экспорт в JSON...", this);
    connect(m_actExport, &QAction::triggered,
            this, &BoardWindow::exportToJson);

    m_actImport = new QAction("Импорт из JSON...", this);
    connect(m_actImport, &QAction::triggered,
            this, &BoardWindow::importFromJson);

    m_actAbout = new QAction("О программе", this);
    connect(m_actAbout, &QAction::triggered, this, &BoardWindow::showAbout);
}

void BoardWindow::createMenus()
{
    QMenu *fileMenu = menuBar()->addMenu("Файл");
    fileMenu->addAction(m_actNewList);
    fileMenu->addAction(m_actSave);
    fileMenu->addSeparator();
    fileMenu->addAction(m_actExport);
    fileMenu->addAction(m_actImport);
    fileMenu->addSeparator();
    fileMenu->addAction("Выход", QKeySequence::Quit, this, &BoardWindow::close);

    QMenu *sortMenu = menuBar()->addMenu("Данные");
    sortMenu->addAction("Сортировать карточки (А → Я)", this, [this]() {
        sortAllCards(true);
    });
    sortMenu->addAction("Сортировать карточки (Я → А)", this, [this]() {
        sortAllCards(false);
    });

    QMenu *syncMenu = menuBar()->addMenu("Синхронизация");
    syncMenu->addAction("Отправить доску...", this, &BoardWindow::onSendBoard);
    syncMenu->addAction("Запустить сервер...", this, &BoardWindow::onStartServer);

    QMenu *helpMenu = menuBar()->addMenu("Справка");
    helpMenu->addAction(m_actAbout);
}

void BoardWindow::createToolBar()
{
    m_toolBar = new QToolBar("Панель", this);
    m_toolBar->setMovable(false);
    addToolBar(m_toolBar);

    QAction *addAction = m_toolBar->addAction("Добавить список");
    connect(addAction, &QAction::triggered,
            this, &BoardWindow::onAddColumnClicked);

    auto *spacer = new QWidget(this);
    spacer->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Preferred);
    m_toolBar->addWidget(spacer);

    m_searchBox = new QLineEdit(this);
    m_searchBox->setPlaceholderText("Поиск карточек...");
    m_searchBox->setClearButtonEnabled(true);
    m_searchBox->setMaximumWidth(240);
    connect(m_searchBox, &QLineEdit::textChanged,
            this, &BoardWindow::onSearchChanged);
    m_toolBar->addWidget(m_searchBox);
}

void BoardWindow::createStatusBar()
{
    m_statusBar = new QStatusBar(this);
    setStatusBar(m_statusBar);
    updateStatusText();
}

// ---------- Колонки ----------

void BoardWindow::addColumn(const QString &title)
{
    auto *column = new ColumnWidget(title, this);
    connect(column, &ColumnWidget::deleteRequested,
            this, &BoardWindow::onColumnDeleteRequested);

    m_columns.append(column);
    if (m_addColumnButton)
        m_columnsLayout->insertWidget(
            m_columnsLayout->indexOf(m_addColumnButton), column);
    else
        m_columnsLayout->addWidget(column);

    updateStatusText();
}

void BoardWindow::addColumnButtonToLayout()
{
    if (m_addColumnButton)
        return;

    m_addColumnButton = new QPushButton("+ Добавить список");
    m_addColumnButton->setObjectName("addColumnButton");
    connect(m_addColumnButton, &QPushButton::clicked,
            this, &BoardWindow::onAddColumnClicked);
    m_columnsLayout->addWidget(m_addColumnButton);
}

void BoardWindow::onAddColumnClicked()
{
    const QString title = QInputDialog::getText(this, "Новый список",
                                                "Название колонки:");
    if (title.trimmed().isEmpty())
        return;

    addColumn(title.trimmed());
    save();
}

void BoardWindow::onColumnDeleteRequested(ColumnWidget *column)
{
    const int index = m_columns.indexOf(column);
    if (index < 0)
        return;

    m_columns.removeAt(index);
    delete column;

    addColumnButtonToLayout();
    updateStatusText();
    save();
}

// ---------- Поиск и сортировка ----------

void BoardWindow::onSearchChanged(const QString &text)
{
    for (ColumnWidget *col : m_columns)
        col->proxy()->setFilterFixedString(text);
}

void BoardWindow::onSortRequested(int column)
{
    if (column < 0 || column >= m_columns.size())
        return;

    QStringList cards = m_columns[column]->cards();
    std::sort(cards.begin(), cards.end());
    m_columns[column]->loadCards(cards);
    updateStatusText();
    save();
}

void BoardWindow::sortAllCards(bool ascending)
{
    for (ColumnWidget *col : m_columns) {
        QStringList cards = col->cards();
        std::sort(cards.begin(), cards.end());
        if (!ascending)
            std::reverse(cards.begin(), cards.end());
        col->loadCards(cards);
    }
    updateStatusText();
    save();
}

// ---------- Сохранение и загрузка ----------

void BoardWindow::save()
{
    if (!m_storage)
        return;

    QVector<QPair<QString, QStringList>> board;
    board.reserve(m_columns.size());
    for (ColumnWidget *c : m_columns)
        board.append(qMakePair(c->title(), c->cards()));

    if (m_storage->saveBoard(board))
        m_statusBar->showMessage("Доска сохранена", 2000);
}

void BoardWindow::rebuildBoard(
        const QVector<QPair<QString, QStringList>> &board)
{
    m_columns.clear();
    m_addColumnButton = nullptr;
    while (m_columnsLayout->count() > 0) {
        QLayoutItem *it = m_columnsLayout->takeAt(0);
        delete it->widget();
        delete it;
    }

    for (const auto &column : board) {
        addColumn(column.first);
        m_columns.last()->loadCards(column.second);
    }
    addColumnButtonToLayout();
    updateStatusText();
}

void BoardWindow::load()
{
    // 1. Пробуем базу.
    QVector<QPair<QString, QStringList>> board = m_storage->loadBoard();
    const bool fromDatabase = !board.isEmpty();

    // 2. База пуста — ищем старый board.json (миграция).
    if (!fromDatabase) {
        // Сначала в каталоге данных, потом рядом с exe (старое место).
        QString jsonPath = PlatformServices::instance().dataDirPath()
                           + "/" + BOARD_FILE_NAME;
        if (!QFile::exists(jsonPath))
            jsonPath = QCoreApplication::applicationDirPath()
                       + "/" + BOARD_FILE_NAME;

        QFile file(jsonPath);
        if (file.open(QIODevice::ReadOnly)) {
            const QJsonDocument doc = QJsonDocument::fromJson(file.readAll());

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
        }
    }

    if (board.isEmpty())
        return;   // нечего загружать — остаются дефолтные колонки

    rebuildBoard(board);

    // 3. Если мигрировали из JSON — сразу переносим в базу.
    if (!fromDatabase) {
        save();
        Logger::instance().info("Данные перенесены из JSON в SQLite");
    }
}

// ---------- Экспорт и импорт ----------

void BoardWindow::exportToJson()
{
    const QString path = QFileDialog::getSaveFileName(
        this, "Экспорт доски", BOARD_FILE_NAME, "JSON (*.json)");
    if (path.isEmpty())
        return;

    QJsonArray cols;
    for (ColumnWidget *c : m_columns) {
        QJsonObject col;
        col["title"] = c->title();
        QJsonArray cards;
        for (const QString &card : c->cards())
            cards.append(card);
        col["cards"] = cards;
        cols.append(col);
    }

    QJsonObject root;
    root["columns"] = cols;

    QFile file(path);
    if (!file.open(QIODevice::WriteOnly)) {
        m_statusBar->showMessage("Не удалось записать файл", 4000);
        return;
    }
    file.write(QJsonDocument(root).toJson());
    file.close();

    m_statusBar->showMessage("Доска экспортирована", 3000);
    Logger::instance().info("Экспорт доски в " + path);
}

void BoardWindow::importFromJson()
{
    const QString path = QFileDialog::getOpenFileName(
        this, "Импорт доски", QString(), "JSON (*.json)");
    if (path.isEmpty())
        return;

    QFile file(path);
    if (!file.open(QIODevice::ReadOnly)) {
        m_statusBar->showMessage("Не удалось открыть файл", 4000);
        return;
    }

    const QJsonDocument doc = QJsonDocument::fromJson(file.readAll());
    QJsonArray cols = doc.array();
    if (doc.isObject())
        cols = doc.object().value("columns").toArray();

    QVector<QPair<QString, QStringList>> board;
    for (const QJsonValue &v : cols) {
        const QJsonObject o = v.toObject();

        QStringList cards;
        for (const QJsonValue &c : o.value("cards").toArray())
            cards << c.toString();

        board.append(qMakePair(o.value("title").toString(), cards));
    }

    if (board.isEmpty()) {
        m_statusBar->showMessage("Файл не содержит доску", 4000);
        return;
    }

    rebuildBoard(board);
    save();
    m_statusBar->showMessage("Доска импортирована", 3000);
    Logger::instance().info("Импорт доски из " + path);
}

// ---------- Статус-бар и справка ----------

void BoardWindow::updateStatusText()
{
    if (!m_statusBar)      // интерфейс ещё не собран — нечего показывать
        return;

    int cardCount = 0;
    for (ColumnWidget *col : m_columns)
        cardCount += col->cards().size();

    m_statusBar->showMessage(QString("Колонок: %1, карточек: %2")
                                 .arg(m_columns.size()).arg(cardCount));
}

void BoardWindow::showAbout()
{
    QMessageBox::about(this, "О программе",
        "MiniTrello — учебный менеджер задач.\n"
        "C++ / Qt 6, архитектура Model-View,\n"
        "хранение в SQLite, синхронизация по TCP.");
}

// ---------- Сетевая синхронизация ----------

void BoardWindow::onSendBoard()
{
    const QString host = QInputDialog::getText(this, "Синхронизация",
                                               "Адрес сервера (хост:порт):");
    if (host.isEmpty())
        return;

    const QStringList parts = host.split(":");
    if (parts.size() != 2) {
        m_statusBar->showMessage("Формат: хост:порт, например localhost:4242",
                                 4000);
        return;
    }

    bool ok = false;
    const quint16 port = parts[1].toUShort(&ok);
    if (!ok) {
        m_statusBar->showMessage("Неверный порт", 4000);
        return;
    }

    QVector<QPair<QString, QStringList>> board;
    for (ColumnWidget *c : m_columns)
        board.append(qMakePair(c->title(), c->cards()));

    QString error;
    if (m_sync->sendBoard(board, parts[0], port, &error))
        m_statusBar->showMessage("Доска отправлена", 3000);
    else
        m_statusBar->showMessage(error, 6000);
}

void BoardWindow::onStartServer()
{
    if (m_sync->isServerRunning()) {
        m_statusBar->showMessage("Сервер уже запущен", 3000);
        return;
    }

    bool ok = false;
    const quint16 port = QInputDialog::getInt(this, "Синхронизация",
                                              "Порт сервера:",
                                              4242, 1024, 65535, 1, &ok);
    if (!ok)
        return;

    QString error;
    if (m_sync->startServer(port, &error))
        m_statusBar->showMessage(QString("Сервер слушает порт %1").arg(port),
                                 3000);
    else
        m_statusBar->showMessage(error, 6000);
}
