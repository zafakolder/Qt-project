#include <QApplication>
#include "boardwindow.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    app.setStyleSheet(R"(
        QMainWindow, QWidget#board {
            background-color: #0079bf;
        }
        QScrollArea {
            background: transparent;
            border: none;
        }
        QScrollArea > QWidget > QWidget {
            background: transparent;
        }
        QWidget#boardHeader {
            background-color: #026aa7;
        }
        QLabel#boardTitle {
            color: white;
            font-size: 18px;
            font-weight: bold;
        }
        QFrame#column {
            background-color: #ebecf0;
            border-radius: 8px;
        }
        QLabel#columnTitle {
            color: #5e6c84;
            font-weight: bold;
            font-size: 14px;
            padding: 10px 12px 4px 12px;
        }
        QListWidget {
            background: transparent;
            border: none;
            outline: 0;
            font-size: 14px;
        }
        QListWidget::item {
            background: white;
            border-radius: 6px;
            margin: 4px 8px;
            padding: 8px;
            color: #172b4d;
        }
        QListWidget::item:hover {
            background: #f4f5f7;
        }
        QListWidget::item:selected {
            background: #deebff;
            border: 1px solid #0079bf;
        }
        QLineEdit {
            background: white;
            border: 1px solid #dfe1e6;
            border-radius: 6px;
            padding: 8px;
            margin: 4px 8px 0 8px;
            color: #172b4d;
        }
        QLineEdit:focus {
            border: 1px solid #0079bf;
        }
        QPushButton#addCard {
            color: #5e6c84;
            background: transparent;
            border: none;
            border-radius: 6px;
            padding: 8px;
            text-align: left;
            font-size: 14px;
        }
        QPushButton#addCard:hover {
            background: #dfe1e6;
            color: #172b4d;
        }
        QPushButton#addColumn {
            color: white;
            background: rgba(255, 255, 255, 0.25);
            border: none;
            border-radius: 8px;
            padding: 10px 16px;
            font-size: 14px;
            font-weight: bold;
        }
        QPushButton#addColumn:hover {
            background: rgba(255, 255, 255, 0.35);
        }
        QMenu {
            background: white;
            border: 1px solid #dfe1e6;
            border-radius: 6px;
            padding: 4px;
        }
        QMenu::item {
            padding: 6px 20px;
            color: #172b4d;
        }
        QMenu::item:selected {
            background: #deebff;
        }
        QScrollBar:vertical {
            background: transparent;
            width: 8px;
            margin: 4px;
        }
        QScrollBar::handle:vertical {
            background: rgba(0, 0, 0, 0.25);
            border-radius: 4px;
            min-height: 30px;
        }
        QScrollBar::add-line:vertical, QScrollBar::sub-line:vertical {
            height: 0;
        }

        QPushButton#deleteColumn {
            color: #5e6c84;
            background: transparent;
            border: none;
            font-size: 13px;
            border-radius: 4px;
        }
        QPushButton#deleteColumn:hover {
            background: #dfe1e6;
            color: #172b4d;
        }

    )");

    BoardWindow window;
    window.show();
    return app.exec();
}
