#pragma once

#include "Console.h"

class Figure {
public:
    virtual ~Figure() = default;
    virtual void Draw(const ConsoleSize& size) const = 0;
    virtual void Erase(const ConsoleSize& size) const = 0;
};
