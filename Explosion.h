#pragma once

#include "ArrayList.h"
#include "Figure.h"
#include "Line.h"
#include "RandomGenerator.h"
#include "Symbol.h"

class Explosion final : public Figure {
public:
    Explosion(ExplosionOrigin origin, int maxRadius, RandomGenerator& rng);

    // Переходит к следующему радиусу или завершает последний этап.
    void Advance();
    [[nodiscard]] bool IsFinished() const noexcept;

    void Draw(const ConsoleSize& size) const override;
    void Erase(const ConsoleSize& size) const override;

private:
    void CreateStage();

    ExplosionOrigin m_origin;
    int m_radius;
    int m_maxRadius;
    bool m_finished;
    RandomGenerator& m_rng;
    ArrayList<Symbol> m_symbols;
};
