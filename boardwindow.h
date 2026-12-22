#ifndef BOARDWINDOW_H
#define BOARDWINDOW_H

#include <QMainWindow>
#include <QList>
#include <QVector>
#include <QPair>
#include <QStringList>

class QAction;
class QToolBar;
class QStatusBar;
class QLineEdit;
class QPushButton;
class QTimer;
class QHBoxLayout;
class ColumnWidget;
class SyncService;
class SqlStorage;

// Главное окно доски: колонки с карточками, меню, панель инструментов,
// поиск, сортировка, сохранение в SQLite и сетевая синхронизация.
class BoardWindow : public QMainWindow
{
    Q_OBJECT
public:
    explicit BoardWindow(QWidget *parent = nullptr);

protected:
    void closeEvent(QCloseEvent *event) override;

private slots:
    void onAddColumnClicked();
    void onColumnDeleteRequested(ColumnWidget *column);
    void onSearchChanged(const QString &text);
    void onSortRequested(int column);
    void exportToJson();
    void importFromJson();
    void showAbout();
    void onSendBoard();
    void onStartServer();

private:
    void createActions();
    void createMenus();
    void createToolBar();
    void createStatusBar();
    void addColumn(const QString &title);
    void addColumnButtonToLayout();
    void updateStatusText();
    void save();
    void rebuildBoard(const QVector<QPair<QString, QStringList>> &board);
    void load();
    void sortAllCards(bool ascending);

    QList<ColumnWidget *> m_columns;
    QHBoxLayout *m_columnsLayout = nullptr;
    QPushButton *m_addColumnButton = nullptr;
    QTimer *m_autoSaveTimer = nullptr;
    QToolBar *m_toolBar = nullptr;
    QStatusBar *m_statusBar = nullptr;
    QLineEdit *m_searchBox = nullptr;

    QAction *m_actNewList = nullptr;
    QAction *m_actSave = nullptr;
    QAction *m_actExport = nullptr;
    QAction *m_actImport = nullptr;
    QAction *m_actAbout = nullptr;

    SyncService *m_sync = nullptr;
    SqlStorage *m_storage = nullptr;
};
#endif
