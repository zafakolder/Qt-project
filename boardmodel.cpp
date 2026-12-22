#include "boardmodel.h"

BoardModel::BoardModel(QObject *parent)
    : QAbstractListModel(parent)
{
}

int BoardModel::rowCount(const QModelIndex &parent) const
{
    return parent.isValid() ? 0 : m_cards.size();
}

QVariant BoardModel::data(const QModelIndex &index, int role) const
{
    if (!index.isValid() || index.row() >= m_cards.size())
        return QVariant();

    if (role == Qt::DisplayRole || role == Qt::EditRole)
        return m_cards.at(index.row());
    return QVariant();
}

bool BoardModel::setData(const QModelIndex &index, const QVariant &value, int role)
{
    if (!index.isValid() || index.row() >= m_cards.size() || role != Qt::EditRole)
        return false;

    const QString text = value.toString().trimmed();
    if (text.isEmpty())                       // валидация: пустую карточку не сохраняем
        return false;

    m_cards[index.row()] = text;
    emit dataChanged(index, index, {Qt::DisplayRole, Qt::EditRole});
    return true;
}

Qt::ItemFlags BoardModel::flags(const QModelIndex &index) const
{
    if (!index.isValid())
        return Qt::ItemIsDropEnabled;         // разрешаем бросать в пустое место списка

    return QAbstractListModel::flags(index) | Qt::ItemIsEditable
           | Qt::ItemIsDragEnabled | Qt::ItemIsSelectable | Qt::ItemIsDropEnabled;
}

bool BoardModel::insertRows(int row, int count, const QModelIndex &parent)
{
    if (parent.isValid() || count <= 0)
        return false;
    if (row < 0 || row > m_cards.size())
        row = m_cards.size();

    beginInsertRows({}, row, row + count - 1);
    for (int i = 0; i < count; ++i)
        m_cards.insert(row, QString());
    endInsertRows();
    return true;
}

bool BoardModel::removeRows(int row, int count, const QModelIndex &parent)
{
    if (parent.isValid() || count <= 0)
        return false;
    if (row < 0 || row + count > m_cards.size())
        return false;

    beginRemoveRows({}, row, row + count - 1);
    for (int i = 0; i < count; ++i)
        m_cards.removeAt(row);
    endRemoveRows();
    return true;
}

Qt::DropActions BoardModel::supportedDragActions() const
{
    return Qt::MoveAction;
}

void BoardModel::addCard(const QString &text)
{
    const QString clean = text.trimmed();
    if (clean.isEmpty())
        return;

    const int row = m_cards.size();
    beginInsertRows({}, row, row);
    m_cards.append(clean);
    endInsertRows();
}

bool BoardModel::moveCard(int from, int to)
{
    if (from < 0 || from >= m_cards.size())
        return false;
    to = qBound(0, to, m_cards.size());
    if (to == from || to == from + 1)         // позиция не изменилась
        return true;

    const QString text = m_cards.at(from);

    // НЕ beginMoveRows: QSortFilterProxyModel не умеет корректно маппить
    // перемещения строк — карточка «пропадает» из представления.
    // Удаление + вставку прокси обрабатывает всегда правильно.
    beginRemoveRows({}, from, from);
    m_cards.removeAt(from);
    endRemoveRows();

    const int insertRow = (to > from) ? to - 1 : to;
    beginInsertRows({}, insertRow, insertRow);
    m_cards.insert(insertRow, text);
    endInsertRows();
    return true;
}


bool BoardModel::removeCardByText(const QString &text)
{
    const int row = m_cards.indexOf(text);
    if (row < 0)
        return false;
    return removeRows(row, 1);
}

QStringList BoardModel::cards() const
{
    return m_cards;
}

void BoardModel::setCards(const QStringList &texts)
{
    beginResetModel();
    m_cards.clear();
    for (const QString &t : texts) {
        const QString clean = t.trimmed();
        if (!clean.isEmpty())
            m_cards.append(clean);
    }
    endResetModel();
}
