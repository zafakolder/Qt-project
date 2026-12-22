#include "boardfilterproxy.h"
#include "boardmodel.h"

BoardFilterProxyModel::BoardFilterProxyModel(QObject *parent)
    : QSortFilterProxyModel(parent)
{
}

void BoardFilterProxyModel::setSearchText(const QString &text)
{
    if (m_searchText == text)
        return;
    m_searchText = text;
    invalidateFilter();                       // пересчитать видимость строк
}

void BoardFilterProxyModel::sortAscending()
{
    sort(0, Qt::AscendingOrder);
}

void BoardFilterProxyModel::sortDescending()
{
    sort(0, Qt::DescendingOrder);
}

void BoardFilterProxyModel::resetSorting()
{
    sort(-1);                                 // сброс сортировки: порядок модели
}

bool BoardFilterProxyModel::filterAcceptsRow(int sourceRow,
                                             const QModelIndex &sourceParent) const
{
    if (m_searchText.isEmpty())
        return true;

    const QModelIndex idx = sourceModel()->index(sourceRow, 0, sourceParent);
    const QString text = idx.data(Qt::DisplayRole).toString();
    return text.contains(m_searchText, Qt::CaseInsensitive);
}

bool BoardFilterProxyModel::lessThan(const QModelIndex &left,
                                     const QModelIndex &right) const
{
    return QString::compare(left.data(Qt::DisplayRole).toString(),
                            right.data(Qt::DisplayRole).toString(),
                            Qt::CaseInsensitive) < 0;
}
