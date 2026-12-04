#pragma once
#include <string>
#include <iostream>
#include <stdexcept>
#include <cctype>

struct Term {
    enum Type { NUMBER, OPERATOR, OPEN_BRACKET, CLOSE_BRACKET };
    Type type;
    double value; 
    char op;      
    Term(): type(NUMBER), value(0), op(0) {}

    Term(Type t, double v = 0, char o = 0) : type(t), value(v), op(o) {}

    int getPriority() const {
        if (op == '+' || op == '-') return 1;
        if (op == '*' || op == '/') return 2;
        return 0;
    }
};

template <typename T>
class Vector {
    T* data; size_t capacity; size_t current_size;
public:
    Vector() : capacity(2), current_size(0) { data = new T[capacity]; }
    ~Vector() { delete[] data; }
    void push_back(const T& v) {
        if (current_size == capacity) {
            capacity *= 2;
            T* nd = new T[capacity];
            for (size_t i = 0; i < current_size; ++i) nd[i] = data[i];
            delete[] data; data = nd;
        }
        data[current_size++] = v;
    }
    T& operator[](size_t i) { return data[i]; }
    size_t size() const { return current_size; }
    bool empty() const { return current_size == 0; }
    void clear() { current_size = 0; }
};

template <typename T>
class Stack {
    T* data; size_t top_idx; size_t capacity;
public:
    Stack() : capacity(10), top_idx(0) { data = new T[capacity]; }
    ~Stack() { delete[] data; }
    void push(const T& v) {
        if (top_idx == capacity) {
            capacity *= 2;
            T* nd = new T[capacity];
            for (size_t i = 0; i < top_idx; ++i) nd[i] = data[i];
            delete[] data; data = nd;
        }
        data[top_idx++] = v;
    }
    void pop() { if (top_idx > 0) --top_idx; }
    T& top() { return data[top_idx - 1]; }
    bool empty() const { return top_idx == 0; }
};

template <typename T>
class Queue {
    T* data; size_t head, tail, capacity, count;
public:
    Queue() : capacity(10), head(0), tail(0), count(0) { data = new T[capacity]; }
    ~Queue() { delete[] data; }
    void push(const T& v) {
        if (count == capacity) {
            capacity *= 2;
            T* nd = new T[capacity];
            for (size_t i = 0; i < count; ++i) nd[i] = data[(head + i) % capacity];
            delete[] data; data = nd; head = 0; tail = count;
        }
        data[tail] = v;
        tail = (tail + 1) % capacity;
        ++count;
    }
    void pop() { if (count > 0) { head = (head + 1) % capacity; --count; } }
    T& front() { return data[head]; }
    bool empty() const { return count == 0; }
    size_t size() const { return count; }
};

class Translator {
    Vector<Term> terms;
    Vector<Term> polish_notation;
    void lexer(const std::string& expression);
    bool syntax_analysis();
    void convert_to_polish_notation();
public:
    Translator() = default;
    double evaluate(const std::string& expression);
};