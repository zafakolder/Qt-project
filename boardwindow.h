#pragma once

#include <QMainWindow>
#include <QVector>

class QHBoxLayout;
class QPushButton;
class ColumnWidget;

class BoardWindow : public QMainWindow
{
    Q_OBJECT
public:
    explicit BoardWindow(QWidget *parent = nullptr);

protected:
    void closeEvent(QCloseEvent *event) override;

private slots:
    void onAddColumnClicked();
    void onColumnDeleteRequested(ColumnWidget *column);   // <-- НОВОЕ

private:
    void addColumn(const QString &title);
    void load();
    void save();
    void addColumnButtonToLayout();


    QHBoxLayout *columnsLayout_;
    QVector<ColumnWidget *> columns_;
};
