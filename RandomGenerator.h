// Небольшая обёртка над генератором случайных чисел.

#pragma once

#include <chrono>
#include <random>
#include <utility>

class RandomGenerator final {
public:
    // Создаёт генератор со случайным seed.
    RandomGenerator() {
        std::random_device device;
        const auto seed = static_cast<std::mt19937::result_type>(device()) ^
            static_cast<std::mt19937::result_type>(
                std::chrono::steady_clock::now().time_since_epoch().count());
        m_engine.seed(seed);
    }

    // Возвращает случайное число в диапазоне [min, max].
    [[nodiscard]] int Next(int min, int max) {
        if (min > max) {
            std::swap(min, max);
        }

        std::uniform_int_distribution<int> distribution(min, max);
        return distribution(m_engine);
    }

private:
    std::mt19937 m_engine;
};
