// Линия движется слева направо и может терять символы при взрывах.

#pragma once

#include <optional>

#include "Figure.h"
#include "LinkedList.h"
#include "RandomGenerator.h"
#include "Symbol.h"

struct ExplosionOrigin {
    short x;
    short y;
};

class Line final : public Figure {
public:
    Line(int length, short axisRow, short fieldWidth, ConsoleColor color, RandomGenerator& rng);

    // Возвращает центр взрыва, если он произошёл на этом шаге.
    std::optional<ExplosionOrigin> Crawl(int explosionProbability);
    [[nodiscard]] bool IsFinished() const noexcept;

    void Draw(const ConsoleSize& size) const override;
    void Erase(const ConsoleSize& size) const override;

private:
    [[nodiscard]] short RowForColumn(short column) const noexcept;

    int m_length;
    short m_axisRow;
    short m_fieldWidth;
    ConsoleColor m_color;
    int m_step;
    RandomGenerator& m_rng;
    LinkedList<Symbol> m_symbols;
};
