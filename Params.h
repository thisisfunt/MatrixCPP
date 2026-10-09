// Параметры приложения и ограничения допустимых значений.

#pragma once

struct AppParams {
    int speed = 1;
    int length = 1;
    bool epilepsyMode = false;
};

inline constexpr int kMinSpeed = 1;
inline constexpr int kMaxSpeed = 30;
inline constexpr int kMinLength = 1;
inline constexpr int kMaxLength = 30;
inline constexpr int kEscKey = 27;
inline constexpr int kConsolePollIntervalMs = 10;
