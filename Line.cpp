// Реализация движения линии.

#include "Line.h"

namespace {
bool IsVisible(const Symbol& symbol, const ConsoleSize& size) {
    return symbol.GetX() >= 0 && symbol.GetX() < size.width &&
           symbol.GetY() >= 0 && symbol.GetY() < size.height;
}
}

Line::Line(int length, short axisRow, short fieldWidth, ConsoleColor color, RandomGenerator& rng)
    : m_length(length),
      m_axisRow(axisRow),
      m_fieldWidth(fieldWidth),
      m_color(color),
      m_step(0),
      m_rng(rng) {
}

std::optional<ExplosionOrigin> Line::Crawl(int explosionProbability) {
    if (IsFinished()) {
        return std::nullopt;
    }

    if (m_step < m_fieldWidth) {
        const short column = static_cast<short>(m_step);
        const char value = static_cast<char>(m_rng.Next(static_cast<int>('!'), static_cast<int>('~')));
        m_symbols.push_back(Symbol(value, column, RowForColumn(column), m_color));
    }
    if (m_symbols.size() > static_cast<std::size_t>(m_length) ||
        (m_step >= m_fieldWidth && !m_symbols.empty())) {
        m_symbols.pop_front();
    }
    ++m_step;

    if (!m_symbols.empty() && m_rng.Next(1, 1000) <= explosionProbability) {
        const Symbol& head = m_symbols.back();
        const ExplosionOrigin origin{head.GetX(), head.GetY()};
        m_symbols.pop_back();
        --m_length;
        if (m_length == 0) {
            m_symbols.clear();
        }
        return origin;
    }
    return std::nullopt;
}

bool Line::IsFinished() const noexcept {
    return m_length == 0 || (m_step >= m_fieldWidth && m_symbols.empty());
}

void Line::Draw(const ConsoleSize& size) const {
    for (const Symbol& symbol : m_symbols) {
        if (IsVisible(symbol, size)) {
            symbol.Draw();
        }
    }
}

void Line::Erase(const ConsoleSize& size) const {
    for (const Symbol& symbol : m_symbols) {
        if (IsVisible(symbol, size)) {
            symbol.Erase();
        }
    }
}

short Line::RowForColumn(short column) const noexcept {
    return static_cast<short>(m_axisRow + (column % 2));
}
