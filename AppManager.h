// Менеджер приложения: параметры, диалог и запуск анимации.

#pragma once

#include <chrono>
#include <memory>
#include <string>
#include <string_view>

#include "ArrayList.h"
#include "Explosion.h"
#include "LinkedList.h"
#include "Line.h"
#include "Params.h"
#include "RandomGenerator.h"

class AppManager final {
public:
    // Создаёт менеджер и инициализирует консоль.
    AppManager();

    // Возвращает консоль в исходное состояние при закрытии.
    ~AppManager();

    AppManager(const AppManager&) = delete;
    AppManager& operator=(const AppManager&) = delete;
    AppManager(AppManager&&) = delete;
    AppManager& operator=(AppManager&&) = delete;

    // Запускает приложение и возвращает код выхода.
    int Run(int argc, char* argv[]);

private:
    // Разбирает аргументы командной строки и диалоговый ввод.
    bool ParseCommandLine(int argc, char* argv[], bool& helpShown);

    // Запускает диалог ввода параметров.
    bool RunDialog();

    // Печатает справку по использованию программы.
    void PrintHelp() const;

    // Главный цикл анимации.
    bool RunAnimation();

    // Создаёт новую линию с выбранной строкой и цветом.
    std::unique_ptr<Line> CreateLine();

    // Формирует случайные моменты запуска линий на одну секунду.
    void CreateSpawnSchedule();

    // Ожидает ближайшего события, проверяя запрос выхода.
    bool WaitUntil(std::chrono::steady_clock::time_point deadline);

    // Проверяет и распаковывает целое число с диапазоном.
    static bool TryParseInt(std::string_view text, int min, int max, int& value, std::string& error);

    // Проверяет флаг Y/N без учёта регистра.
    static bool TryParseFlag(std::string_view text, bool& value);

    AppParams m_params;
    RandomGenerator m_rng;
    struct ActiveLine {
        std::unique_ptr<Line> line;
        std::chrono::steady_clock::time_point nextStep;
    };
    struct ActiveExplosion {
        std::unique_ptr<Explosion> explosion;
        std::chrono::steady_clock::time_point nextStep;
    };

    LinkedList<ActiveLine> m_lines;
    LinkedList<ActiveExplosion> m_explosions;
    ArrayList<int> m_spawnOffsets;
    std::size_t m_nextSpawnIndex = 0;
    std::chrono::steady_clock::time_point m_cycleStart;
};
