// Класс линии, которая ползёт по экрану слева направо.

#pragma once

#include <vector>

#include "ConsoleColor.h"
#include "RandomGenerator.h"
#include "Symbol.h"

class Line final {
public:
    // Создаёт линию заданной длины и цвета.
    Line(int length, short axisRow, short fieldWidth, ConsoleColor color, RandomGenerator& rng);

    // Выполняет один шаг движения линии.
    void Crawl();

    // Возвращает true, если линия полностью ушла за правую границу.
    [[nodiscard]] bool IsFinished() const noexcept;

private:
    // Возвращает строку символа для колонки по формуле зигзага.
    [[nodiscard]] short RowForColumn(short column) const noexcept;

    int m_length;
    short m_axisRow;
    short m_fieldWidth;
    ConsoleColor m_color;
    int m_step;
    RandomGenerator& m_rng;
    std::vector<Symbol> m_symbols;
};
