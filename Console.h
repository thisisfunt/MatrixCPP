// Служебный класс для работы с консолью Windows.

#pragma once

#include <string>

#include "ConsoleColor.h"

// Размер видимой области окна консоли.
struct ConsoleSize {
    short width = 0;
    short height = 0;
};

class Console final {
public:
    Console() = delete;

    // Инициализирует вывод консоли и выставляет UTF-8.
    static bool Initialize();

    // Возвращает консоль в исходное состояние после анимации.
    static void Restore();

    // Подготавливает окно к запуску анимации.
    static void EnterAnimationMode();

    // Возвращает размеры видимой области окна.
    static ConsoleSize GetSize();

    // Устанавливает цвет текста и фона.
    static void SetColor(ConsoleColor text, ConsoleColor background = ConsoleColor::Black);

    // Перемещает курсор в координаты относительно видимого окна.
    static void GotoXY(short x, short y);

    // Выводит один символ в указанной позиции с нужным цветом.
    static void PutCharAt(short x, short y, char ch, ConsoleColor color);

    // Собирает кадр в памяти и выводит его одним вызовом.
    static void BeginFrame(const ConsoleSize& size);
    static bool PresentFrame();

    // Очищает окно консоли.
    static void Clear();

    // Проверяет, не была ли запрошена остановка программы.
    static bool IsExitRequested();

    // Читает строку ввода с подсказкой.
    static std::string ReadLine(const std::string& prompt, bool& isEof);

    // Печатает строку в стандартный вывод.
    static void PrintLine(const std::string& text);
};
