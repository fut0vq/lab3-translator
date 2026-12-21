#ifndef STACK_AND_QUEUE_TSTACK_H
#define STACK_AND_QUEUE_TSTACK_H

#include <cstddef>
#include <stdexcept>
#include <type_traits>
#include <utility>
#include <vector>

template <class T, class TContainer = std::vector<T>>
class TStack {
    static_assert(std::is_same<T, typename TContainer::value_type>::value,
                  "TStack: TContainer::value_type must be the same as T");
    TContainer data_;
public:
    using value_type = T;
    using container_type = TContainer;
    using size_type = std::size_t;

    TStack() = default;
    explicit TStack(const TContainer& container) : data_(container) {}
    explicit TStack(TContainer&& container) : data_(std::move(container)) {}

    // положить элемент на вершину
    void push(const T& value) {
        data_.push_back(value);
    }

    void push(T&& value) {
        data_.push_back(std::move(value));
    }

    // убрать верхний элемент
    void pop() {
        if (data_.empty())
            throw std::out_of_range("TStack::pop(): stack is empty");
        data_.pop_back();
    }

    // доступ к верхнему элементу
    T& top() {
        if (data_.empty())
            throw std::out_of_range("TStack::top(): stack is empty");
        return data_.back();
    }

    const T& top() const {
        if (data_.empty())
            throw std::out_of_range("TStack::top(): stack is empty");
        return data_.back();
    }

    bool empty() const noexcept { return data_.empty(); }
    size_type size() const noexcept { return data_.size(); }
    void clear() noexcept { data_.clear(); }

    void swap(TStack& other) {
        using std::swap;
        swap(data_, other.data_);
    }

    // сравнение
    bool operator==(const TStack& other) const { return data_ == other.data_; }
    bool operator!=(const TStack& other) const { return !(*this == other); }

    // сортировка
    void SortStack() {
        TStack sorted;
        while (!empty()) {
            T value = std::move(top());
            pop();
            while (!sorted.empty() && sorted.top() > value) {
                push(std::move(sorted.top()));
                sorted.pop();
            }
            sorted.push(std::move(value));
        }
        while (!sorted.empty()) {
            push(std::move(sorted.top()));
            sorted.pop();
        }
    }
};

#endif