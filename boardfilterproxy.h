#pragma once

#include <QSortFilterProxyModel>

/**
 * @class BoardFilterProxyModel
 * @brief Прокси над BoardModel: поиск по тексту и сортировка (п. 13–15 чек-листа).
 *
 * Окно доски задает строку поиска через setSearchText(); прокси скрывает
 * карточки, не содержащие её. Сортировка включается методами
 * sortAscending()/sortDescending(), сбрасывается через resetSorting().
 */
class BoardFilterProxyModel : public QSortFilterProxyModel
{
    Q_OBJECT
public:
    explicit BoardFilterProxyModel(QObject *parent = nullptr);

public slots:
    void setSearchText(const QString &text);
    void sortAscending();
    void sortDescending();
    void resetSorting();

protected:
    bool filterAcceptsRow(int sourceRow, const QModelIndex &sourceParent) const override;
    bool lessThan(const QModelIndex &left, const QModelIndex &right) const override;

private:
    QString m_searchText;   // что ищем; пустая строка = без фильтра
};
