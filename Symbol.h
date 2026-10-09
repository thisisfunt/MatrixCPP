// Класс символа, который рисует себя и стирает в нужной позиции.

#pragma once

#include "ConsoleColor.h"

class Symbol final {
public:
    // Создаёт пустой символ для буфера.
    Symbol();

    // Создаёт символ с позицией и цветом.
    Symbol(char value, short x, short y, ConsoleColor color);

    // Рисует символ в консоли.
    void Draw() const;

    // Стирает символ пробелом.
    void Erase() const;

    [[nodiscard]] char GetValue() const noexcept;
    [[nodiscard]] short GetX() const noexcept;
    [[nodiscard]] short GetY() const noexcept;
    [[nodiscard]] ConsoleColor GetColor() const noexcept;

private:
    char m_value;
    short m_x;
    short m_y;
    ConsoleColor m_color;
};
