#include "boardwindow.h"
#include "columnwidget.h"

#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QScrollArea>
#include <QLabel>
#include <QPushButton>
#include <QInputDialog>
#include <QCloseEvent>
#include <QFile>
#include <QJsonDocument>
#include <QJsonArray>
#include <QJsonObject>
#include <QMessageBox>

BoardWindow::BoardWindow(QWidget *parent)
    : QMainWindow(parent)
{
    setWindowTitle("MiniTrello");
    resize(1020, 640);

    auto *central = new QWidget;
    central->setObjectName("board");
    setCentralWidget(central);

    auto *vbox = new QVBoxLayout(central);
    vbox->setContentsMargins(0, 0, 0, 0);
    vbox->setSpacing(0);

    auto *header = new QWidget;
    header->setObjectName("boardHeader");
    header->setFixedHeight(52);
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
    columnsLayout_ = new QHBoxLayout(board);
    columnsLayout_->setContentsMargins(12, 12, 12, 12);
    columnsLayout_->setSpacing(12);

    for (const QString &t : {"Сделать", "В работе", "Готово"})
        addColumn(t);

    addColumnButtonToLayout();

    scroll->setWidget(board);
    vbox->addWidget(scroll);

    load();
}

void BoardWindow::addColumn(const QString &title)
{
    auto *column = new ColumnWidget(title);
    columnsLayout_->addWidget(column);
    columns_.append(column);

    // <-- НОВОЕ: именно здесь сигнал колонки соединяется с обработчиком доски
    connect(column, &ColumnWidget::deleteRequested,
            this, &BoardWindow::onColumnDeleteRequested);
}

void BoardWindow::onAddColumnClicked()
{
    bool ok = false;
    const QString name = QInputDialog::getText(this, "Новый список",
                                               "Название списка:", QLineEdit::Normal,
                                               QString(), &ok);
    if (ok && !name.trimmed().isEmpty())
        addColumn(name.trimmed());
}

void BoardWindow::onColumnDeleteRequested(ColumnWidget *column)   // <-- НОВОЕ
{
    if (!column)
        return;

    const auto answer = QMessageBox::question(
        this,
        "Удаление списка",
        QString("Удалить список «%1» и все карточки в нём?").arg(column->title()));

    if (answer != QMessageBox::Yes)
        return;

    columns_.removeOne(column);
    columnsLayout_->removeWidget(column);
    column->deleteLater();
}

void BoardWindow::load()
{
    QFile file("board.json");
    if (!file.open(QIODevice::ReadOnly))
        return;

    const QJsonDocument doc = QJsonDocument::fromJson(file.readAll());
    QJsonArray cols = doc.array();
    if (doc.isObject())
        cols = doc.object().value("columns").toArray();
    if (cols.isEmpty())
        return;

    columns_.clear();
    while (columnsLayout_->count() > 0) {
        QLayoutItem *it = columnsLayout_->takeAt(0);
        delete it->widget();
        delete it;
    }

    for (const QJsonValue &v : cols) {
        const QJsonObject o = v.toObject();
        addColumn(o.value("title").toString());

        QStringList cards;
        for (const QJsonValue &c : o.value("cards").toArray())
            cards << c.toString();
        columns_.last()->loadCards(cards);
    }

    addColumnButtonToLayout();
}
void BoardWindow::addColumnButtonToLayout()
{
    auto *addColumnButton = new QPushButton("+ Добавить список");
    addColumnButton->setObjectName("addColumn");
    connect(addColumnButton, &QPushButton::clicked,
            this, &BoardWindow::onAddColumnClicked);
    columnsLayout_->addWidget(addColumnButton);
    columnsLayout_->addStretch();
}


void BoardWindow::save()
{
    QJsonArray cols;
    for (ColumnWidget *c : columns_) {
        QJsonObject o;
        o["title"] = c->title();
        QJsonArray cards;
        for (const QString &t : c->cards())
            cards.append(t);
        o["cards"] = cards;
        cols.append(o);
    }

    QFile file("board.json");
    if (file.open(QIODevice::WriteOnly))
        file.write(QJsonDocument(cols).toJson());
}

void BoardWindow::closeEvent(QCloseEvent *event)
{
    save();
    event->accept();
}
