#pragma once

#include <cstddef>
#include <iterator>
#include <stdexcept>
#include <utility>

#include "List.h"

template <typename T>
class LinkedList final : public List<T> {
    struct Node {
        explicit Node(T value) : value(std::move(value)) {}
        T value;
        Node* prev = nullptr;
        Node* next = nullptr;
    };

public:
    template <typename Value>
    class Iterator {
        friend class LinkedList;
        explicit Iterator(Node* node) : m_node(node) {}

    public:
        using iterator_category = std::forward_iterator_tag;
        using value_type = T;
        using difference_type = std::ptrdiff_t;
        using pointer = Value*;
        using reference = Value&;

        reference operator*() const {
            return m_node->value;
        }

        pointer operator->() const {
            return &m_node->value;
        }

        Iterator& operator++() {
            m_node = m_node->next;
            return *this;
        }

        Iterator operator++(int) {
            Iterator previous = *this;
            ++(*this);
            return previous;
        }

        bool operator==(const Iterator& other) const {
            return m_node == other.m_node;
        }

        bool operator!=(const Iterator& other) const {
            return !(*this == other);
        }

    private:
        Node* m_node;
    };

    using iterator = Iterator<T>;
    using const_iterator = Iterator<const T>;

    LinkedList() = default;
    ~LinkedList() override {
        clear();
    }

    LinkedList(const LinkedList& other) {
        LinkedList copy;
        for (const T& value : other) {
            copy.push_back(value);
        }
        swap(copy);
    }

    LinkedList(LinkedList&& other) noexcept {
        swap(other);
    }
    LinkedList& operator=(LinkedList other) noexcept {
        swap(other);
        return *this;
    }

    void push_back(T value) override {
        insert(m_size, std::move(value));
    }

    void insert(std::size_t index, T value) override {
        if (index > m_size) {
            throw std::out_of_range("LinkedList::insert");
        }
        Node* next = index == m_size ? nullptr : findNode(index);
        Node* node = new Node(std::move(value));
        node->next = next;
        node->prev = next ? next->prev : m_tail;

        if (node->prev) {
            node->prev->next = node;
        } else {
            m_head = node;
        }
        if (next) {
            next->prev = node;
        } else {
            m_tail = node;
        }
        ++m_size;
    }

    void remove(std::size_t index) override {
        erase(iterator(findNode(index)));
    }

    [[nodiscard]] std::size_t size() const noexcept override {
        return m_size;
    }

    [[nodiscard]] bool empty() const noexcept {
        return m_size == 0;
    }

    T& back() {
        if (empty()) {
            throw std::out_of_range("LinkedList::back");
        }
        return m_tail->value;
    }
    const T& back() const {
        if (empty()) {
            throw std::out_of_range("LinkedList::back");
        }
        return m_tail->value;
    }
    void pop_front() {
        remove(0);
    }
    void pop_back() {
        if (empty()) {
            throw std::out_of_range("LinkedList::pop_back");
        }
        erase(iterator(m_tail));
    }

    iterator erase(iterator position) {
        Node* node = position.m_node;
        if (!node) {
            throw std::out_of_range("LinkedList::erase");
        }
        Node* next = node->next;
        if (node->prev) {
            node->prev->next = next;
        } else {
            m_head = next;
        }
        if (next) {
            next->prev = node->prev;
        } else {
            m_tail = node->prev;
        }
        delete node;
        --m_size;
        return iterator(next);
    }

    void clear() noexcept {
        while (m_head) {
            Node* next = m_head->next;
            delete m_head;
            m_head = next;
        }
        m_tail = nullptr;
        m_size = 0;
    }

    iterator begin() noexcept { return iterator(m_head); }
    iterator end() noexcept { return iterator(nullptr); }
    const_iterator begin() const noexcept { return const_iterator(m_head); }
    const_iterator end() const noexcept { return const_iterator(nullptr); }

private:
    Node* findNode(std::size_t index) const {
        if (index >= m_size) {
            throw std::out_of_range("LinkedList index");
        }

        Node* node = m_head;
        for (std::size_t i = 0; i < index; ++i) {
            node = node->next;
        }
        return node;
    }

    void swap(LinkedList& other) noexcept {
        std::swap(m_head, other.m_head);
        std::swap(m_tail, other.m_tail);
        std::swap(m_size, other.m_size);
    }

    Node* m_head = nullptr;
    Node* m_tail = nullptr;
    std::size_t m_size = 0;
};
