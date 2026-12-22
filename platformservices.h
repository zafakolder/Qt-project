#pragma once

#include <QString>

/**
 * @class PlatformServices
 * @brief Всё платформенно-зависимое в одном месте (этап «Кроссплатформенность»).
 *
 * Пути к данным и логу зависят от ОС: на Windows это %APPDATA%/MiniTrello,
 * на Linux — ~/.local/share/MiniTrello. Остальной код спрашивает пути
 * здесь и не знает, под чем запущен.
 */
class PlatformServices
{
public:
    static PlatformServices &instance();

    PlatformServices(const PlatformServices &) = delete;
    PlatformServices &operator=(const PlatformServices &) = delete;

    QString dataDirPath() const;   // каталог для board.db и данных
    QString logFilePath() const;   // полный путь к app.log
    QString osName() const;        // "Windows" или "Linux" — для диалога «О программе»

private:
    PlatformServices();
};
