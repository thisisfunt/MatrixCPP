// Менеджер приложения: параметры, диалог и запуск анимации.

#pragma once

#include <chrono>
#include <memory>
#include <string>
#include <string_view>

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
    void RunAnimation();

    // Создаёт новую линию с выбранной строкой и цветом.
    std::unique_ptr<Line> CreateLine();

    // Ожидает следующего шага анимации.
    bool WaitForNextStep(std::chrono::steady_clock::time_point& nextTick);

    // Проверяет и распаковывает целое число с диапазоном.
    static bool TryParseInt(std::string_view text, int min, int max, int& value, std::string& error);

    // Проверяет флаг Y/N без учёта регистра.
    static bool TryParseFlag(std::string_view text, bool& value);

    AppParams m_params;
    RandomGenerator m_rng;
    std::unique_ptr<Line> m_line;
};
