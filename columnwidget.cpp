#include "columnwidget.h"

#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QMenu>
#include <QAction>
#include <QDragEnterEvent>
#include <QDropEvent>
#include <QMimeData>
#include <QDataStream>

// ==================== CardListWidget ====================

CardListWidget::CardListWidget(QWidget *parent)
    : QListWidget(parent)
{
    setDragDropMode(QAbstractItemView::DragDrop);
    setDefaultDropAction(Qt::MoveAction);
    setSelectionMode(QAbstractItemView::SingleSelection);
    setEditTriggers(QAbstractItemView::DoubleClicked); // двойной клик — редактирование
    setContextMenuPolicy(Qt::CustomContextMenu);

    connect(this, &QWidget::customContextMenuRequested,
            this, &CardListWidget::showCardMenu);
}

void CardListWidget::addCard(const QString &text)
{
    const QString clean = text.trimmed();
    if (clean.isEmpty())
        return;

    auto *item = new QListWidgetItem(clean);
    item->setFlags(item->flags() | Qt::ItemIsEditable
                   | Qt::ItemIsDragEnabled | Qt::ItemIsSelectable);
    addItem(item);
}

QStringList CardListWidget::cardTexts() const
{
    QStringList result;
    for (int i = 0; i < count(); ++i)
        result << item(i)->text();
    return result;
}

void CardListWidget::dragEnterEvent(QDragEnterEvent *event)
{
    if (event->mimeData()->hasFormat("application/x-qabstractitemmodeldatalist"))
        event->acceptProposedAction();
    else
        QListWidget::dragEnterEvent(event);
}

void CardListWidget::dropEvent(QDropEvent *event)
{
    // Перетаскивание внутри своей колонки — стандартная логика Qt.
    if (event->source() == this) {
        QListWidget::dropEvent(event);
        return;
    }

    // Перетаскивание из другой колонки.
    auto *source = qobject_cast<CardListWidget *>(event->source());
    if (!source)
        return;

    QByteArray encoded =
        event->mimeData()->data("application/x-qabstractitemmodeldatalist");
    QDataStream stream(&encoded, QIODevice::ReadOnly);

    while (!stream.atEnd()) {
        int row, col;
        QMap<int, QVariant> roles;
        stream >> row >> col >> roles;

        const QString text = roles.value(Qt::DisplayRole).toString();
        if (text.isEmpty())
            continue;

        removeCardByText(text, source);
        addCard(text);
    }
    event->acceptProposedAction();
}

void CardListWidget::removeCardByText(const QString &text, CardListWidget *source)
{
    for (int i = 0; i < source->count(); ++i) {
        if (source->item(i)->text() == text) {
            delete source->takeItem(i);
            break;
        }
    }
}

void CardListWidget::showCardMenu(const QPoint &pos)
{
    QListWidgetItem *item = itemAt(pos);
    if (!item)
        return;

    QMenu menu(this);
    QAction *editAction = menu.addAction("Редактировать");
    QAction *deleteAction = menu.addAction("Удалить");

    QAction *chosen = menu.exec(mapToGlobal(pos));
    if (chosen == deleteAction) {
        delete item;
    } else if (chosen == editAction) {
        editItem(item); // открывает редактирование на месте
    }
}

// ==================== ColumnWidget ====================

ColumnWidget::ColumnWidget(const QString &title, QWidget *parent)
    : QFrame(parent)
{
    setObjectName("column");
    setFixedWidth(280);

    setContextMenuPolicy(Qt::CustomContextMenu);
    connect(this, &QWidget::customContextMenuRequested,
            this, &ColumnWidget::showColumnMenu);

    auto *layout = new QVBoxLayout(this);
    layout->setContentsMargins(0, 0, 0, 8);
    layout->setSpacing(2);

    // Шапка колонки: заголовок + кнопка удаления
    auto *headerRow = new QWidget;
    auto *headerLayout = new QHBoxLayout(headerRow);
    headerLayout->setContentsMargins(12, 10, 8, 0);
    headerLayout->setSpacing(4);

    titleLabel_ = new QLabel(title);
    titleLabel_->setObjectName("columnTitle");
    headerLayout->addWidget(titleLabel_);
    headerLayout->addStretch();

    deleteButton_ = new QPushButton("✕");
    deleteButton_->setObjectName("deleteColumn");
    deleteButton_->setFixedWidth(24);
    deleteButton_->setToolTip("Удалить список");
    headerLayout->addWidget(deleteButton_);

    layout->addWidget(headerRow);

    connect(deleteButton_, &QPushButton::clicked, this, [this] {
        emit deleteRequested(this);
    });

    list_ = new CardListWidget(this);
    layout->addWidget(list_, 1);

    input_ = new QLineEdit;
    input_->setPlaceholderText("Введите текст карточки…");
    layout->addWidget(input_);

    auto *addButton = new QPushButton("+ Добавить карточку");
    addButton->setObjectName("addCard");
    layout->addWidget(addButton);

    connect(addButton, &QPushButton::clicked, this, &ColumnWidget::onAddClicked);
    connect(input_, &QLineEdit::returnPressed, this, &ColumnWidget::onAddClicked);
}

void ColumnWidget::onAddClicked()
{
    addCard(input_->text());
    input_->clear();
    input_->setFocus();
}

void ColumnWidget::addCard(const QString &text)
{
    list_->addCard(text);
}

void ColumnWidget::loadCards(const QStringList &texts)
{
    for (const QString &t : texts)
        list_->addCard(t);
}

QStringList ColumnWidget::cards() const
{
    return list_->cardTexts();
}

QString ColumnWidget::title() const
{
    return titleLabel_->text();
}

void ColumnWidget::showColumnMenu(const QPoint &pos)
{
    QMenu menu(this);
    QAction *deleteAction = menu.addAction("Удалить список");

    QAction *chosen = menu.exec(mapToGlobal(pos));
    if (chosen == deleteAction)
        emit deleteRequested(this);
}
