#pragma once

#include <QFrame>
#include <QListWidget>

class QLabel;
class QLineEdit;
class QPushButton;

// Список карточек: поддерживает перетаскивание внутри колонки
// и перенос карточки из другой колонки.
class CardListWidget : public QListWidget
{
    Q_OBJECT
public:
    explicit CardListWidget(QWidget *parent = nullptr);

    void addCard(const QString &text);
    QStringList cardTexts() const;

protected:
    void dragEnterEvent(QDragEnterEvent *event) override;
    void dropEvent(QDropEvent *event) override;

private slots:
    void showCardMenu(const QPoint &pos);

private:
    void removeCardByText(const QString &text, CardListWidget *source);
};

// Колонка: заголовок, список карточек и поле добавления.
class ColumnWidget : public QFrame
{
    Q_OBJECT
public:
    explicit ColumnWidget(const QString &title, QWidget *parent = nullptr);

    void addCard(const QString &text);
    void loadCards(const QStringList &texts);
    QStringList cards() const;
    QString title() const;

signals:
    void deleteRequested(ColumnWidget *column);   // <-- НОВОЕ

private slots:
    void onAddClicked();
    void showColumnMenu(const QPoint &pos);       // <-- НОВОЕ (контекстное меню, можно оставить)

private:
    QLabel *titleLabel_;
    CardListWidget *list_;
    QLineEdit *input_;
    QPushButton *deleteButton_;                   // <-- НОВОЕ
};
