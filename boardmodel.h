#pragma once

#include <QAbstractListModel>
#include <QStringList>

/**
 * @class BoardModel
 * @brief Модель списка карточек одной колонки (Model-View, п. 8 чек-листа).
 *
 * Хранит тексты карточек и поддерживает добавление, редактирование,
 * удаление и перемещение. Drag & Drop реализован стандартными
 * insertRows/removeRows/moveRows.
 */
class BoardModel : public QAbstractListModel
{
    Q_OBJECT
public:
    explicit BoardModel(QObject *parent = nullptr);

    int rowCount(const QModelIndex &parent = {}) const override;
    QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const override;
    bool setData(const QModelIndex &index, const QVariant &value,
                 int role = Qt::EditRole) override;
    Qt::ItemFlags flags(const QModelIndex &index) const override;

    bool insertRows(int row, int count, const QModelIndex &parent = {}) override;
    bool removeRows(int row, int count, const QModelIndex &parent = {}) override;
    Qt::DropActions supportedDragActions() const override;

    /** Добавляет карточку в конец; пустая строка игнорируется. */
    void addCard(const QString &text);
    /** Перемещает карточку с позиции from на позицию to. */
    bool moveCard(int from, int to);
    /** Удаляет первую карточку с данным текстом (для переноса между колонками). */
    bool removeCardByText(const QString &text);

    QStringList cards() const;
    void setCards(const QStringList &texts);

private:
    QStringList m_cards;   // тексты карточек по порядку
};
