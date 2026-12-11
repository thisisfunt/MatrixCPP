// Параметры приложения и ограничения допустимых значений.

#pragma once

struct AppParams {
    int frequency = 1;
    int speed = 1;
    int length = 1;
    bool epilepsyMode = false;
    int explosionProbability = 1;
    int minExplosionRadius = 1;
    int maxExplosionRadius = 1;
};

inline constexpr int kMinFrequency = 1;
inline constexpr int kMaxFrequency = 30;
inline constexpr int kMinSpeed = 1;
inline constexpr int kMaxSpeed = 30;
inline constexpr int kMinLength = 1;
inline constexpr int kMaxLength = 30;
inline constexpr int kMinExplosionProbability = 1;
inline constexpr int kMaxExplosionProbability = 1000;
inline constexpr int kMinExplosionRadius = 1;
inline constexpr int kMaxExplosionRadius = 10;
inline constexpr int kEscKey = 27;
inline constexpr int kConsolePollIntervalMs = 10;
