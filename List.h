#pragma once

#include <cstddef>

template <typename T>
class List {
public:
    virtual ~List() = default;
    virtual void push_back(T value) = 0;
    virtual void insert(std::size_t index, T value) = 0;
    virtual void remove(std::size_t index) = 0;
    [[nodiscard]] virtual std::size_t size() const noexcept = 0;
};
