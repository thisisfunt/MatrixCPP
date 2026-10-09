// Управление параметрами, диалогом и циклом анимации.

#include "AppManager.h"

#include <algorithm>
#include <charconv>
#include <cstring>
#include <iostream>
#include <string>
#include <thread>

#include "Console.h"

namespace {
std::string Trim(std::string_view text) {
    while (!text.empty() && (text.front() == ' ' || text.front() == '\t' || text.front() == '\r' ||
                            text.front() == '\n')) {
        text.remove_prefix(1);
    }

    while (!text.empty() && (text.back() == ' ' || text.back() == '\t' || text.back() == '\r' ||
                            text.back() == '\n')) {
        text.remove_suffix(1);
    }

    return std::string(text);
}
}  // namespace

AppManager::AppManager() {
    Console::Initialize();
}

AppManager::~AppManager() {
    Console::Restore();
}

int AppManager::Run(int argc, char* argv[]) {
    bool helpShown = false;
    if (!ParseCommandLine(argc, argv, helpShown)) {
        return 1;
    }

    if (helpShown) {
        return 0;
    }

    if (!Console::Initialize()) {
        std::cerr << "Ошибка: консоль недоступна.\n";
        return 2;
    }

    const ConsoleSize size = Console::GetSize();
    if (size.height < 3 || size.width < 1) {
        std::cerr << "Ошибка: окно консоли слишком мало. Требуется высота не менее 3 строк.\n";
        return 2;
    }

    Console::EnterAnimationMode();
    RunAnimation();
    return 0;
}

bool AppManager::ParseCommandLine(int argc, char* argv[], bool& helpShown) {
    if (argc == 1) {
        return RunDialog();
    }

    if (argc == 2) {
        const std::string_view argument = argv[1];
        if (argument == "--help" || argument == "/?") {
            helpShown = true;
            PrintHelp();
            return true;
        }

        std::cerr << "Ошибка: неверные аргументы.\nСм. matrix.exe --help\n";
        return false;
    }

    if (argc == 4) {
        int speed = 0;
        int length = 0;
        bool epilepsyMode = false;
        std::string error;

        if (!TryParseInt(argv[1], kMinSpeed, kMaxSpeed, speed, error)) {
            std::cerr << "Ошибка: скорость линий " << error << ".\nСм. matrix.exe --help\n";
            return false;
        }

        if (!TryParseInt(argv[2], kMinLength, kMaxLength, length, error)) {
            std::cerr << "Ошибка: длина линии " << error << ".\nСм. matrix.exe --help\n";
            return false;
        }

        if (!TryParseFlag(argv[3], epilepsyMode)) {
            std::cerr << "Ошибка: режим эпилепсии должен быть Y или N.\nСм. matrix.exe --help\n";
            return false;
        }

        m_params.speed = speed;
        m_params.length = length;
        m_params.epilepsyMode = epilepsyMode;
        return true;
    }

    std::cerr << "Ошибка: неверное количество аргументов.\nСм. matrix.exe --help\n";
    return false;
}

bool AppManager::RunDialog() {
    for (int question = 0; question < 3; ++question) {
        std::string prompt;
        if (question == 0) {
            prompt = "Введите скорость линий (1-30): ";
        } else if (question == 1) {
            prompt = "Введите длину линии (1-30): ";
        } else {
            prompt = "Режим эпилепсии [Y/N]: ";
        }

        bool isEof = false;
        const std::string input = Console::ReadLine(prompt, isEof);
        if (isEof) {
            std::cerr << "Ошибка: конец ввода. Завершение программы.\n";
            return false;
        }

        int value = 0;
        bool flagValue = false;
        std::string error;

        if (question == 0 && !TryParseInt(input, kMinSpeed, kMaxSpeed, value, error)) {
            std::cerr << "Ошибка: скорость линий " << error << ". Повторите ввод.\n";
            --question;
            continue;
        }

        if (question == 1 && !TryParseInt(input, kMinLength, kMaxLength, value, error)) {
            std::cerr << "Ошибка: длина линии " << error << ". Повторите ввод.\n";
            --question;
            continue;
        }

        if (question == 2 && !TryParseFlag(input, flagValue)) {
            std::cerr << "Ошибка: режим эпилепсии должен быть Y или N. Повторите ввод.\n";
            --question;
            continue;
        }

        if (question == 0) {
            m_params.speed = value;
        } else if (question == 1) {
            m_params.length = value;
        } else {
            m_params.epilepsyMode = flagValue;
        }
    }

    return true;
}

void AppManager::PrintHelp() const {
    std::cout << "Матрица: начало\n";
    std::cout << "Синтаксис: matrix.exe <скорость> <длина> <Y|N>\n\n";
    std::cout << "  скорость  - целое число от 1 до 30 символов в секунду\n";
    std::cout << "  длина    - целое число от 1 до 30 символов\n";
    std::cout << "  режим     - Y или N, регистр не важен\n\n";
    std::cout << "Примеры:\n";
    std::cout << "  matrix.exe\n";
    std::cout << "  matrix.exe 23 8 Y\n";
    std::cout << "  matrix.exe --help\n\n";
    std::cout << "Выход: Esc или Ctrl+C\n";
}

void AppManager::RunAnimation() {
    std::chrono::steady_clock::time_point nextTick = std::chrono::steady_clock::now();

    while (!Console::IsExitRequested()) {
        m_line = CreateLine();
        if (!m_line) {
            std::cerr << "Ошибка: окно консоли слишком мало для анимации.\n";
            return;
        }

        while (!m_line->IsFinished()) {
            if (Console::IsExitRequested()) {
                return;
            }

            m_line->Crawl();
            if (!WaitForNextStep(nextTick)) {
                return;
            }
        }

        m_line.reset();
        nextTick = std::chrono::steady_clock::now();
    }
}

std::unique_ptr<Line> AppManager::CreateLine() {
    const ConsoleSize size = Console::GetSize();
    if (size.height < 3 || size.width < 1) {
        return nullptr;
    }

    const int axisRow = m_rng.Next(0, size.height - 3);
    ConsoleColor color = ConsoleColor::LightGreen;
    if (m_params.epilepsyMode) {
        color = static_cast<ConsoleColor>(m_rng.Next(1, 15));
    }

    return std::make_unique<Line>(m_params.length, static_cast<short>(axisRow), size.width, color, m_rng);
}

bool AppManager::WaitForNextStep(std::chrono::steady_clock::time_point& nextTick) {
    // Накопление nextTick позволяет поддерживать ровный темп даже при небольших задержках.
    const std::chrono::milliseconds interval(1000 / m_params.speed);

    while (true) {
        if (Console::IsExitRequested()) {
            return false;
        }

        const auto now = std::chrono::steady_clock::now();
        if (now >= nextTick) {
            nextTick += interval;
            return true;
        }

        const auto remaining = std::chrono::duration_cast<std::chrono::milliseconds>(nextTick - now);
        const auto sleepFor = std::min(remaining, std::chrono::milliseconds(kConsolePollIntervalMs));
        std::this_thread::sleep_for(sleepFor);
    }
}

bool AppManager::TryParseInt(std::string_view text, int min, int max, int& value, std::string& error) {
    const std::string trimmed = Trim(text);

    if (trimmed.empty()) {
        error = "пусто";
        return false;
    }

    if (trimmed[0] == '+' || trimmed[0] == '-') {
        error = "не является целым числом";
        return false;
    }

    for (const char ch : trimmed) {
        if (ch < '0' || ch > '9') {
            error = "не является целым числом";
            return false;
        }
    }

    int parsed = 0;
    const auto result = std::from_chars(trimmed.data(), trimmed.data() + trimmed.size(), parsed);
    if (result.ec == std::errc::invalid_argument || result.ec == std::errc::result_out_of_range ||
        result.ptr != trimmed.data() + trimmed.size()) {
        error = "не является целым числом";
        return false;
    }

    if (parsed < min || parsed > max) {
        error = "вне диапазона " + std::to_string(min) + "–" + std::to_string(max);
        return false;
    }

    value = parsed;
    return true;
}

bool AppManager::TryParseFlag(std::string_view text, bool& value) {
    const std::string trimmed = Trim(text);
    if (trimmed == "Y" || trimmed == "y") {
        value = true;
        return true;
    }

    if (trimmed == "N" || trimmed == "n") {
        value = false;
        return true;
    }

    return false;
}