#include "columnwidget.h"
#include "boardmodel.h"
#include "boardfilterproxy.h"
#include "logger.h"

#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QMenu>
#include <QAction>
#include <QMessageBox>
#include <QDrag>
#include <QDragEnterEvent>
#include <QDropEvent>
#include <QMimeData>
#include <QDataStream>
#include <QDebug>

namespace {
constexpr int COLUMN_WIDTH        = 280;
constexpr int DELETE_BUTTON_WIDTH = 24;

const char *CARD_MIME_FORMAT = "application/x-qabstractitemmodeldatalist";
}

// ==================== CardListWidget ====================

CardListWidget::CardListWidget(BoardModel *model, BoardFilterProxyModel *proxy,
                               QWidget *parent)
    : QListView(parent)
    , m_model(model)
    , m_proxy(proxy)
{
    setModel(m_proxy);

    // Явно включаем и источник, и приёмник перетаскивания
    setDragEnabled(true);
    setAcceptDrops(true);
    viewport()->setAcceptDrops(true);

    setDragDropMode(QAbstractItemView::DragDrop);
    setDefaultDropAction(Qt::CopyAction);   // НЕ MoveAction: см. dropEvent и startDrag
    setDragDropOverwriteMode(false);
    setSelectionMode(QAbstractItemView::SingleSelection);
    setEditTriggers(QAbstractItemView::DoubleClicked);
    setContextMenuPolicy(Qt::CustomContextMenu);
    setDropIndicatorShown(true);

    connect(this, &QWidget::customContextMenuRequested,
            this, &CardListWidget::showCardMenu);
}

void CardListWidget::dragEnterEvent(QDragEnterEvent *event)
{
    if (event->mimeData()->hasFormat(CARD_MIME_FORMAT))
        event->acceptProposedAction();
    else
        QListView::dragEnterEvent(event);
}

// Принимаем перенос и во время движения курсора, иначе стандартный
// dragMoveEvent может отклонить его до dropEvent
void CardListWidget::dragMoveEvent(QDragMoveEvent *event)
{
    if (event->mimeData()->hasFormat(CARD_MIME_FORMAT))
        event->acceptProposedAction();
    else
        QListView::dragMoveEvent(event);
}

// Перетаскивание: внутри колонки — перемещение через модель,
// между колонками — чтение MIME-потока источника и перенос текста.
void CardListWidget::dropEvent(QDropEvent *event)
{
    qDebug() << "dropEvent вызван, source ="
             << (event->source() == this ? "своя" : "чужая");

    // Куда бросаем: по индексу под курсором; с учётом прокси, если применён
    // поиск или сортировка (строки прокси не совпадают со строками модели)
    const QModelIndex dropIndex = indexAt(event->position().toPoint());
    int to = m_model->rowCount();
    if (dropIndex.isValid()) {
        const QModelIndex sourceDrop = m_proxy->mapToSource(dropIndex);
        to = sourceDrop.row();
        if (dropIndicatorPosition() == QAbstractItemView::BelowItem)
            ++to;
    }

    // 1. Внутри своей колонки.
    if (event->source() == this) {
        const QModelIndexList selected = selectionModel()->selectedIndexes();
        if (selected.isEmpty()) {
            event->ignore();
            return;
        }

        const int from = m_proxy->mapToSource(selected.first()).row();
        if (!m_model->moveCard(from, to)) {
            event->ignore();
            return;
        }

        // Действие, отличное от MoveAction: иначе Qt посчитает карточку
        // «перенесённой стандартным способом» и сам удалит строку-источник.
        event->setDropAction(Qt::CopyAction);
        event->accept();
        return;
    }

    // 2. Из другой колонки: достаём её модель (возможно, через прокси).
    auto *sourceView = qobject_cast<CardListWidget *>(event->source());
    if (!sourceView)
        return;

    BoardFilterProxyModel *srcProxy =
        qobject_cast<BoardFilterProxyModel *>(sourceView->model());

    QAbstractItemModel *srcModel = sourceView->model();
    if (srcProxy)
        srcModel = srcProxy->sourceModel();
    auto *src = qobject_cast<BoardModel *>(srcModel);
    if (!src)
        return;

    QByteArray encoded = event->mimeData()->data(CARD_MIME_FORMAT);
    QDataStream stream(&encoded, QIODevice::ReadOnly);

    while (!stream.atEnd()) {
        int row = 0, col = 0;
        QMap<int, QVariant> roles;
        stream >> row >> col >> roles;

        const QString text = roles.value(Qt::DisplayRole).toString();
        if (text.isEmpty())
            continue;

        // Удаляем именно ту строку, которую тащили, а не первую с тем же текстом
        if (srcProxy)
            src->removeRow(srcProxy->mapToSource(srcProxy->index(row, 0)).row());
        else
            src->removeRow(row);

        m_model->addCard(text);
    }

    event->setDropAction(Qt::CopyAction);
    event->accept();
}

// Своя реализация drag: стандартная после успешного drop с MoveAction
// удаляет строки источника (clearOrRemove) — это и съедало карточку.
// Здесь источник не трогаем: перенос полностью выполняет dropEvent.
void CardListWidget::startDrag(Qt::DropActions /*supportedActions*/)
{
    const QModelIndexList indexes = selectionModel()->selectedIndexes();
    if (indexes.isEmpty())
        return;

    QDrag *drag = new QDrag(this);
    drag->setMimeData(model()->mimeData(indexes));
    drag->exec(Qt::MoveAction | Qt::CopyAction, Qt::CopyAction);
    // Возвращаемое действие намеренно игнорируем: никаких удалений источника.
}

void CardListWidget::showCardMenu(const QPoint &pos)
{
    const QModelIndex index = indexAt(pos);
    if (!index.isValid())
        return;

    QMenu menu(this);
    QAction *editAction = menu.addAction("Редактировать");
    QAction *deleteAction = menu.addAction("Удалить");

    QAction *chosen = menu.exec(viewport()->mapToGlobal(pos));
    if (chosen == deleteAction) {
        const auto answer = QMessageBox::question(
            this, "Удаление карточки",
            QString("Удалить карточку «%1»?").arg(index.data().toString()));
        if (answer == QMessageBox::Yes) {
            Logger::instance().info(QString("Карточка удалена: %1")
                                    .arg(index.data().toString()));
            // Через mapToSource: при активном поиске строки прокси
            // не совпадают со строками модели
            m_model->removeRow(m_proxy->mapToSource(index).row());
        }
    } else if (chosen == editAction) {
        edit(index);
    }
}

// ==================== ColumnWidget ====================

ColumnWidget::ColumnWidget(const QString &title, QWidget *parent)
    : QFrame(parent)
{
    setObjectName("column");
    setFixedWidth(COLUMN_WIDTH);

    setContextMenuPolicy(Qt::CustomContextMenu);
    connect(this, &QWidget::customContextMenuRequested,
            this, &ColumnWidget::showColumnMenu);

    auto *layout = new QVBoxLayout(this);
    layout->setContentsMargins(0, 0, 0, 8);
    layout->setSpacing(2);

    auto *headerRow = new QWidget;
    auto *headerLayout = new QHBoxLayout(headerRow);
    headerLayout->setContentsMargins(12, 10, 8, 0);
    headerLayout->setSpacing(4);

    m_titleLabel = new QLabel(title);
    m_titleLabel->setObjectName("columnTitle");
    headerLayout->addWidget(m_titleLabel);
    headerLayout->addStretch();

    m_deleteButton = new QPushButton("✕");
    m_deleteButton->setObjectName("deleteColumn");
    m_deleteButton->setFixedWidth(DELETE_BUTTON_WIDTH);
    m_deleteButton->setToolTip("Удалить список");
    headerLayout->addWidget(m_deleteButton);

    layout->addWidget(headerRow);

    connect(m_deleteButton, &QPushButton::clicked, this, [this] {
        emit deleteRequested(this);
    });

    m_model = new BoardModel(this);
    m_proxy = new BoardFilterProxyModel(this);
    m_proxy->setSourceModel(m_model);

    m_list = new CardListWidget(m_model, m_proxy, this);
    layout->addWidget(m_list, 1);

    m_input = new QLineEdit;
    m_input->setPlaceholderText("Введите текст карточки…");
    layout->addWidget(m_input);

    auto *addButton = new QPushButton("+ Добавить карточку");
    addButton->setObjectName("addCard");
    layout->addWidget(addButton);

    connect(addButton, &QPushButton::clicked, this, &ColumnWidget::onAddClicked);
    connect(m_input, &QLineEdit::returnPressed, this, &ColumnWidget::onAddClicked);
}

void ColumnWidget::onAddClicked()
{
    addCard(m_input->text());
    m_input->clear();
    m_input->setFocus();
}

void ColumnWidget::addCard(const QString &text)
{
    m_model->addCard(text);
    Logger::instance().info(QString("Колонка «%1»: добавлена карточка «%2»")
                            .arg(title(), text.trimmed()));
}

void ColumnWidget::loadCards(const QStringList &texts)
{
    m_model->setCards(texts);
}

QStringList ColumnWidget::cards() const
{
    return m_model->cards();
}

QString ColumnWidget::title() const
{
    return m_titleLabel->text();
}

void ColumnWidget::applySearchFilter(const QString &text)
{
    m_proxy->setSearchText(text);
}

void ColumnWidget::showColumnMenu(const QPoint &pos)
{
    QMenu menu(this);
    QAction *sortAsc  = menu.addAction("Сортировать А-Я");
    QAction *sortDesc = menu.addAction("Сортировать Я-А");
    menu.addSeparator();
    QAction *deleteAction = menu.addAction("Удалить список");

    QAction *chosen = menu.exec(mapToGlobal(pos));
    if (chosen == deleteAction)
        emit deleteRequested(this);
    else if (chosen == sortAsc)
        m_proxy->sortAscending();             // сортировка, п. 15
    else if (chosen == sortDesc)
        m_proxy->sortDescending();
}

void ColumnWidget::sortAscending()
{
    m_proxy->sortAscending();
}

void ColumnWidget::sortDescending()
{
    m_proxy->sortDescending();
}

void ColumnWidget::resetSorting()
{
    m_proxy->resetSorting();
}
