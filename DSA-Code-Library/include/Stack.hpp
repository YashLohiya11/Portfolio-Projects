#ifndef STACK_HPP
#define STACK_HPP

#include <stdexcept>
#include <vector>

// ============================================================
// Stack<T> - LIFO structure backed by a dynamic array
// Push / Pop / Top / Empty all O(1) amortized
// ============================================================
template <typename T>
class Stack {
private:
    std::vector<T> data;

public:
    void push(const T& val) { data.push_back(val); }

    void pop() {
        if (empty()) throw std::underflow_error("Stack::pop() called on empty stack");
        data.pop_back();
    }

    T& top() {
        if (empty()) throw std::underflow_error("Stack::top() called on empty stack");
        return data.back();
    }

    const T& top() const {
        if (empty()) throw std::underflow_error("Stack::top() called on empty stack");
        return data.back();
    }

    bool empty() const { return data.empty(); }
    size_t size() const { return data.size(); }
};

#endif // STACK_HPP
