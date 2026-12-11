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
    return RunAnimation() ? 0 : 2;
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

    if (argc == 8) {
        int frequency = 0;
        int speed = 0;
        int length = 0;
        bool epilepsyMode = false;
        int explosionProbability = 0;
        int minRadius = 0;
        int maxRadius = 0;
        std::string error;

        if (!TryParseInt(argv[1], kMinFrequency, kMaxFrequency, frequency, error)) {
            std::cerr << "Ошибка: частота появления линий " << error << ".\nСм. matrix.exe --help\n";
            return false;
        }

        if (!TryParseInt(argv[2], kMinSpeed, kMaxSpeed, speed, error)) {
            std::cerr << "Ошибка: скорость линий " << error << ".\nСм. matrix.exe --help\n";
            return false;
        }

        if (!TryParseInt(argv[3], kMinLength, kMaxLength, length, error)) {
            std::cerr << "Ошибка: длина линии " << error << ".\nСм. matrix.exe --help\n";
            return false;
        }

        if (!TryParseFlag(argv[4], epilepsyMode)) {
            std::cerr << "Ошибка: режим эпилепсии должен быть Y или N.\nСм. matrix.exe --help\n";
            return false;
        }

        if (!TryParseInt(argv[5], kMinExplosionProbability, kMaxExplosionProbability,
                         explosionProbability, error)) {
            std::cerr << "Ошибка: вероятность взрыва " << error << ".\nСм. matrix.exe --help\n";
            return false;
        }
        if (!TryParseInt(argv[6], kMinExplosionRadius, kMaxExplosionRadius, minRadius, error)) {
            std::cerr << "Ошибка: минимальный радиус " << error << ".\nСм. matrix.exe --help\n";
            return false;
        }
        if (!TryParseInt(argv[7], minRadius, kMaxExplosionRadius, maxRadius, error)) {
            std::cerr << "Ошибка: максимальный радиус " << error << ".\nСм. matrix.exe --help\n";
            return false;
        }

        m_params.frequency = frequency;
        m_params.speed = speed;
        m_params.length = length;
        m_params.epilepsyMode = epilepsyMode;
        m_params.explosionProbability = explosionProbability;
        m_params.minExplosionRadius = minRadius;
        m_params.maxExplosionRadius = maxRadius;
        return true;
    }

    std::cerr << "Ошибка: неверное количество аргументов.\nСм. matrix.exe --help\n";
    return false;
}

bool AppManager::RunDialog() {
    for (int question = 0; question < 7; ++question) {
        std::string prompt;
        if (question == 0) {
            prompt = "Введите частоту появления линий (1-30): ";
        } else if (question == 1) {
            prompt = "Введите скорость линий (1-30): ";
        } else if (question == 2) {
            prompt = "Введите длину линии (1-30): ";
        } else if (question == 3) {
            prompt = "Режим эпилепсии [Y/N]: ";
        } else if (question == 4) {
            prompt = "Вероятность взрыва (1-1000 из 1000): ";
        } else if (question == 5) {
            prompt = "Минимальный радиус взрыва (1-10): ";
        } else {
            prompt = "Максимальный радиус взрыва (не меньше минимального, до 10): ";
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

        if (question == 0 && !TryParseInt(input, kMinFrequency, kMaxFrequency, value, error)) {
            std::cerr << "Ошибка: частота появления линий " << error << ". Повторите ввод.\n";
            --question;
            continue;
        }

        if (question == 1 && !TryParseInt(input, kMinSpeed, kMaxSpeed, value, error)) {
            std::cerr << "Ошибка: скорость линий " << error << ". Повторите ввод.\n";
            --question;
            continue;
        }

        if (question == 2 && !TryParseInt(input, kMinLength, kMaxLength, value, error)) {
            std::cerr << "Ошибка: длина линии " << error << ". Повторите ввод.\n";
            --question;
            continue;
        }

        if (question == 3 && !TryParseFlag(input, flagValue)) {
            std::cerr << "Ошибка: режим эпилепсии должен быть Y или N. Повторите ввод.\n";
            --question;
            continue;
        }

        if (question == 4 &&
            !TryParseInt(input, kMinExplosionProbability, kMaxExplosionProbability, value, error)) {
            std::cerr << "Ошибка: вероятность взрыва " << error << ". Повторите ввод.\n";
            --question;
            continue;
        }
        if (question == 5 &&
            !TryParseInt(input, kMinExplosionRadius, kMaxExplosionRadius, value, error)) {
            std::cerr << "Ошибка: минимальный радиус " << error << ". Повторите ввод.\n";
            --question;
            continue;
        }
        if (question == 6 &&
            !TryParseInt(input, m_params.minExplosionRadius, kMaxExplosionRadius, value, error)) {
            std::cerr << "Ошибка: максимальный радиус " << error << ". Повторите ввод.\n";
            --question;
            continue;
        }

        if (question == 0) {
            m_params.frequency = value;
        } else if (question == 1) {
            m_params.speed = value;
        } else if (question == 2) {
            m_params.length = value;
        } else if (question == 3) {
            m_params.epilepsyMode = flagValue;
        } else if (question == 4) {
            m_params.explosionProbability = value;
        } else if (question == 5) {
            m_params.minExplosionRadius = value;
        } else {
            m_params.maxExplosionRadius = value;
        }
    }

    return true;
}

void AppManager::PrintHelp() const {
    std::cout << "Матрица: взрыв\n";
    std::cout << "Синтаксис: matrix.exe <частота> <скорость> <длина> <Y|N> <вероятность> <мин. радиус> <макс. радиус>\n\n";
    std::cout << "  частота  - от 1 до 30 линий в секунду\n";
    std::cout << "  скорость - от 1 до 30 символов в секунду\n";
    std::cout << "  длина    - от 1 до 30 символов\n";
    std::cout << "  режим    - Y или N, регистр не важен\n\n";
    std::cout << "  вероятность - от 1 до 1000 шансов из 1000 на каждом шаге\n";
    std::cout << "  радиусы  - от 1 до 10; максимальный не меньше минимального\n\n";
    std::cout << "Примеры:\n";
    std::cout << "  matrix.exe\n";
    std::cout << "  matrix.exe 3 23 8 Y 100 1 4\n";
    std::cout << "  matrix.exe --help\n\n";
    std::cout << "Выход: Esc или Ctrl+C\n";
}

bool AppManager::RunAnimation() {
    m_lines.clear();
    m_explosions.clear();
    m_cycleStart = std::chrono::steady_clock::now();
    CreateSpawnSchedule();

    while (!Console::IsExitRequested()) {
        auto deadline = m_cycleStart + std::chrono::seconds(1);
        if (m_nextSpawnIndex < m_spawnOffsets.size()) {
            deadline = m_cycleStart + std::chrono::milliseconds(m_spawnOffsets[m_nextSpawnIndex]);
        }
        for (const auto& line : m_lines) {
            deadline = std::min(deadline, line.nextStep);
        }
        for (const auto& explosion : m_explosions) {
            deadline = std::min(deadline, explosion.nextStep);
        }
        if (!WaitUntil(deadline)) {
            return true;
        }

        const ConsoleSize size = Console::GetSize();
        if (size.height < 3 || size.width < 1) {
            std::cerr << "Ошибка: окно консоли слишком мало для анимации.\n";
            return false;
        }
        if (m_nextSpawnIndex < m_spawnOffsets.size() &&
            deadline == m_cycleStart + std::chrono::milliseconds(m_spawnOffsets[m_nextSpawnIndex])) {
            auto line = CreateLine();
            if (!line) {
                std::cerr << "Ошибка: окно консоли слишком мало для анимации.\n";
                return false;
            }
            m_lines.push_back({std::move(line), deadline});
            ++m_nextSpawnIndex;
        } else {
            auto line = std::find_if(m_lines.begin(), m_lines.end(),
                                     [deadline](const ActiveLine& active) {
                                         return active.nextStep == deadline;
                                     });
            if (line != m_lines.end()) {
                const auto origin = line->line->Crawl(m_params.explosionProbability);
                if (origin) {
                    const int radius = m_rng.Next(m_params.minExplosionRadius, m_params.maxExplosionRadius);
                    m_explosions.push_back({
                        std::make_unique<Explosion>(*origin, radius, m_rng),
                        deadline + std::chrono::milliseconds(500)
                    });
                }
                if (line->line->IsFinished()) {
                    m_lines.erase(line);
                } else {
                    line->nextStep += std::chrono::duration_cast<std::chrono::steady_clock::duration>(
                        std::chrono::seconds(1)) / m_params.speed;
                }
            } else {
                auto explosion = std::find_if(m_explosions.begin(), m_explosions.end(),
                    [deadline](const ActiveExplosion& active) { return active.nextStep == deadline; });
                if (explosion != m_explosions.end()) {
                    explosion->explosion->Advance();
                    if (explosion->explosion->IsFinished()) {
                        m_explosions.erase(explosion);
                    } else {
                        explosion->nextStep += std::chrono::milliseconds(500);
                    }
                } else {
                    m_cycleStart += std::chrono::seconds(1);
                    CreateSpawnSchedule();
                }
            }
        }

        Console::BeginFrame(size);
        for (const auto& line : m_lines) {
            line.line->Draw(size);
        }
        for (const auto& explosion : m_explosions) {
            explosion.explosion->Draw(size);
        }
        if (!Console::PresentFrame()) {
            std::cerr << "Ошибка: не удалось вывести кадр в консоль.\n";
            return false;
        }
    }
    return true;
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

void AppManager::CreateSpawnSchedule() {
    m_spawnOffsets.clear();
    m_spawnOffsets.reserve(static_cast<std::size_t>(m_params.frequency));
    for (int index = 0; index < m_params.frequency; ++index) {
        m_spawnOffsets.push_back(m_rng.Next(0, 999));
    }
    std::sort(m_spawnOffsets.begin(), m_spawnOffsets.end());
    m_nextSpawnIndex = 0;
}

bool AppManager::WaitUntil(std::chrono::steady_clock::time_point deadline) {
    while (true) {
        if (Console::IsExitRequested()) {
            return false;
        }

        const auto now = std::chrono::steady_clock::now();
        if (now >= deadline) {
            return true;
        }

        const auto pollInterval = std::chrono::duration_cast<std::chrono::steady_clock::duration>(
            std::chrono::milliseconds(kConsolePollIntervalMs));
        std::this_thread::sleep_for(std::min(deadline - now, pollInterval));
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