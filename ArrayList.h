#pragma once

#include <cstddef>
#include <memory>
#include <stdexcept>
#include <utility>

#include "List.h"

template <typename T>
class ArrayList final : public List<T> {
public:
    ArrayList() = default;
    ~ArrayList() override {
        clear();
        if (m_data) {
            m_alloc.deallocate(m_data, m_capacity);
        }
    }

    ArrayList(const ArrayList& other) {
        ArrayList copy;
        copy.reserve(other.m_size);
        for (const T& value : other) {
            copy.push_back(value);
        }
        swap(copy);
    }
    ArrayList(ArrayList&& other) noexcept {
        swap(other);
    }
    ArrayList& operator=(ArrayList other) noexcept {
        swap(other);
        return *this;
    }

    void push_back(T value) override {
        if (m_size == m_capacity) {
            const std::size_t max = m_alloc.max_size();
            if (m_size == max) {
                throw std::length_error("ArrayList capacity");
            }
            const std::size_t next = m_capacity == 0 ? 1 :
                (m_capacity > max / 2 ? max : m_capacity * 2);
            reserve(next);
        }
        m_alloc.construct(m_data + m_size, std::move(value));
        ++m_size;
    }

    void insert(std::size_t index, T value) override {
        if (index > m_size) {
            throw std::out_of_range("ArrayList::insert");
        }
        if (index == m_size) {
            push_back(std::move(value));
            return;
        }

        if (m_size == m_alloc.max_size()) {
            throw std::length_error("ArrayList capacity");
        }
        ArrayList result;
        result.reserve(m_size + 1);
        for (std::size_t i = 0; i < m_size; ++i) {
            if (i == index) {
                result.push_back(std::move(value));
            }
            result.push_back(std::move_if_noexcept(m_data[i]));
        }
        swap(result);
    }

    void remove(std::size_t index) override {
        if (index >= m_size) {
            throw std::out_of_range("ArrayList::remove");
        }
        for (std::size_t i = index; i + 1 < m_size; ++i) {
            m_data[i] = std::move(m_data[i + 1]);
        }
        --m_size;
        m_alloc.destroy(m_data + m_size);
    }

    [[nodiscard]] std::size_t size() const noexcept override { return m_size; }
    [[nodiscard]] bool empty() const noexcept { return m_size == 0; }
    T& operator[](std::size_t index) { return m_data[index]; }
    const T& operator[](std::size_t index) const { return m_data[index]; }
    T* data() noexcept { return m_data; }
    const T* data() const noexcept { return m_data; }
    T* begin() noexcept { return m_data; }
    T* end() noexcept { return m_size ? m_data + m_size : m_data; }
    const T* begin() const noexcept { return m_data; }
    const T* end() const noexcept { return m_size ? m_data + m_size : m_data; }

    void clear() noexcept {
        while (m_size > 0) {
            --m_size;
            m_alloc.destroy(m_data + m_size);
        }
    }

    void reserve(std::size_t capacity) {
        if (capacity <= m_capacity) {
            return;
        }
        if (capacity > m_alloc.max_size()) {
            throw std::length_error("ArrayList capacity");
        }

        ArrayList result;
        result.m_data = result.m_alloc.allocate(capacity);
        result.m_capacity = capacity;
        for (std::size_t i = 0; i < m_size; ++i) {
            result.push_back(std::move_if_noexcept(m_data[i]));
        }
        swap(result);
    }

private:
    void swap(ArrayList& other) noexcept {
        std::swap(m_data, other.m_data);
        std::swap(m_size, other.m_size);
        std::swap(m_capacity, other.m_capacity);
    }

    std::allocator<T> m_alloc;
    T* m_data = nullptr;
    std::size_t m_size = 0;
    std::size_t m_capacity = 0;
};
