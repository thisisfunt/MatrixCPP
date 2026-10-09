// Реализация логики движения и рисования линии.

#include "Line.h"

#include "Console.h"

Line::Line(int length, short axisRow, short fieldWidth, ConsoleColor color, RandomGenerator& rng)
    : m_length(length <= 0 ? 1 : length),
      m_axisRow(axisRow),
      m_fieldWidth(fieldWidth <= 0 ? 1 : fieldWidth),
      m_color(color),
      m_step(0),
      m_rng(rng),
      m_symbols(static_cast<std::size_t>(m_length), Symbol()) {
}

void Line::Crawl() {
    // Слот хранит символ, который должен быть стёрт на этом шаге.
    const int slot = m_step % m_length;

    if (m_step >= m_length && m_step - m_length < m_fieldWidth) {
        m_symbols[slot].Erase();
    }

    if (m_step < m_fieldWidth) {
        const short column = static_cast<short>(m_step);
        const short row = RowForColumn(column);
        const char value = static_cast<char>(m_rng.Next(static_cast<int>('!'), static_cast<int>('~')));
        m_symbols[slot] = Symbol(value, column, row, m_color);
        m_symbols[slot].Draw();
    }

    ++m_step;
}

bool Line::IsFinished() const noexcept {
    return m_step == m_fieldWidth + m_length;
}

short Line::RowForColumn(short column) const noexcept {
    return static_cast<short>(m_axisRow + (column % 2));
}
