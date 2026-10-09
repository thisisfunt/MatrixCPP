// Реализация поведения символа.

#include "Symbol.h"

#include "Console.h"

Symbol::Symbol()
    : m_value(' '),
      m_x(0),
      m_y(0),
      m_color(ConsoleColor::Black) {
}

Symbol::Symbol(char value, short x, short y, ConsoleColor color)
    : m_value(value),
      m_x(x),
      m_y(y),
      m_color(color) {
}

void Symbol::Draw() const {
    Console::PutCharAt(m_x, m_y, m_value, m_color);
}

void Symbol::Erase() const {
    Console::PutCharAt(m_x, m_y, ' ', ConsoleColor::Black);
}

char Symbol::GetValue() const noexcept {
    return m_value;
}

short Symbol::GetX() const noexcept {
    return m_x;
}

short Symbol::GetY() const noexcept {
    return m_y;
}

ConsoleColor Symbol::GetColor() const noexcept {
    return m_color;
}
