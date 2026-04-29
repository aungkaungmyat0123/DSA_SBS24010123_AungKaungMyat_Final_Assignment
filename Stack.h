#ifndef STACK_H
#define STACK_H

#include <vector>
#include <string>
#include <stdexcept>
#include <iostream>

template <typename T>
class Stack {
private:
    std::vector<T> elements;
    int maxSize;

public:
    explicit Stack(int max) : maxSize(max) {
        if (max <= 0)
            throw std::invalid_argument("Stack size must be greater than 0.");
        elements.reserve(max);
    }

    void push(const T& x) {
        if (isFull())
            throw std::overflow_error("Stack overflow — stack is full.");
        elements.push_back(x);
    }

    T pop() {
        if (isEmpty())
            throw std::underflow_error("Stack underflow — stack is empty.");
        T top = elements.back();
        elements.pop_back();
        return top;
    }

    T peek() const {
        if (isEmpty())
            throw std::underflow_error("Stack is empty — nothing to peek.");
        return elements.back();
    }

    bool isEmpty() const { return elements.empty(); }
    bool isFull()  const { return (int)elements.size() >= maxSize; }
    int  size()    const { return (int)elements.size(); }

    void print(const std::string& label = "Stack") const {
        std::cout << "  " << label << " (top->bottom): [ ";
        for (int i = (int)elements.size() - 1; i >= 0; i--)
            std::cout << elements[i] << " ";
        std::cout << "]\n";
    }
};

#endif