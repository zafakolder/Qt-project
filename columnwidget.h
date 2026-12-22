#pragma once

#include <QFrame>
#include <QListView>
#include <QString>
#include <QStringList>
#include <QWidget>

class BoardModel;
class BoardFilterProxyModel;
class QLabel;
class QLineEdit;
class QPushButton;
class QVBoxLayout;

/**
 * @class CardListWidget
 * @brief Список карточек колонки: QListView над прокси-моделью.
 *
 * Поддерживает перетаскивание карточек внутри колонки (переупорядочивание)
 * и между колонками (перенос через MIME-поток).
 */
class CardListWidget : public QListView
{
    Q_OBJECT
public:
    explicit CardListWidget(BoardModel *model,
                            BoardFilterProxyModel *proxy,
                            QWidget *parent = nullptr);

protected:
    void dragEnterEvent(QDragEnterEvent *event) override;
    void dragMoveEvent(QDragMoveEvent *event) override;
    void dropEvent(QDropEvent *event) override;
    void startDrag(Qt::DropActions supportedActions) override;

private slots:
    void showCardMenu(const QPoint &pos);

private:
    BoardModel *m_model = nullptr;
    BoardFilterProxyModel *m_proxy = nullptr;
};

/**
 * @class ColumnWidget
 * @brief Колонка доски: заголовок, кнопка удаления и список карточек.
 */
class ColumnWidget : public QFrame
{
    Q_OBJECT
public:
    explicit ColumnWidget(const QString &title, QWidget *parent = nullptr);

    QString title() const;
    QStringList cards() const;
    void loadCards(const QStringList &cards);
    void addCard(const QString &text);
    void applySearchFilter(const QString &text);

    /** Прокси-модель колонки — нужна доске для поиска по карточкам. */
    BoardFilterProxyModel *proxy() const { return m_proxy; }

signals:
    /** Пользователь нажал «×» — колонку просят удалить. */
    void deleteRequested(ColumnWidget *column);

private slots:
    void onAddClicked();
    void showColumnMenu(const QPoint &pos);
    void sortAscending();
    void sortDescending();
    void resetSorting();

private:
    QString m_title;

    QLabel *m_titleLabel    = nullptr;
    CardListWidget *m_list  = nullptr;
    QLineEdit *m_input      = nullptr;
    QPushButton *m_addButton    = nullptr;
    QPushButton *m_deleteButton = nullptr;

    BoardModel *m_model            = nullptr;
    BoardFilterProxyModel *m_proxy = nullptr;
};
