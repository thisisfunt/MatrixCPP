#include "Explosion.h"

#include <cstdlib>
#include <limits>

namespace {
bool IsVisible(const Symbol& symbol, const ConsoleSize& size) {
    return symbol.GetX() >= 0 && symbol.GetX() < size.width &&
           symbol.GetY() >= 0 && symbol.GetY() < size.height;
}
}

Explosion::Explosion(ExplosionOrigin origin, int maxRadius, RandomGenerator& rng)
    : m_origin(origin), m_radius(1), m_maxRadius(maxRadius), m_finished(false), m_rng(rng) {
    CreateStage();
}

void Explosion::Advance() {
    if (m_radius == m_maxRadius) {
        m_finished = true;
        m_symbols.clear();
        return;
    }
    ++m_radius;
    CreateStage();
}

bool Explosion::IsFinished() const noexcept {
    return m_finished;
}

void Explosion::Draw(const ConsoleSize& size) const {
    for (const Symbol& symbol : m_symbols) {
        if (IsVisible(symbol, size)) {
            symbol.Draw();
        }
    }
}

void Explosion::Erase(const ConsoleSize& size) const {
    for (const Symbol& symbol : m_symbols) {
        if (IsVisible(symbol, size)) {
            symbol.Erase();
        }
    }
}

void Explosion::CreateStage() {
    m_symbols.clear();
    for (int dy = -m_radius; dy <= m_radius; ++dy) {
        const int dx = m_radius - std::abs(dy);
        const int count = dx == 0 ? 1 : 2;
        for (int index = 0; index < count; ++index) {
            const int x = index == 0 ? -dx : dx;
            const int column = m_origin.x + x;
            const int row = m_origin.y + dy;
            if (column < 0 || row < 0 ||
                column > std::numeric_limits<short>::max() || row > std::numeric_limits<short>::max()) {
                continue;
            }
            const char value = static_cast<char>(m_rng.Next(static_cast<int>('!'), static_cast<int>('~')));
            const auto color = static_cast<ConsoleColor>(m_rng.Next(1, 15));
            m_symbols.push_back(Symbol(value, static_cast<short>(column), static_cast<short>(row), color));
        }
    }
}
