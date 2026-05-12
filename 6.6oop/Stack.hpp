#pragma once
#include <iostream>
#include <stdexcept>

template <typename T> class Stack;
template <typename T> std::ostream& operator<<(std::ostream& out, const Stack<T>& s);

template <typename T>
class Stack {
public:
    typedef T value_type;
    typedef T* iterator;
    typedef const T* const_iterator;
    typedef T& reference;
    typedef const T& const_reference;
    typedef std::size_t size_type;

private:
    static const size_type MIN_SIZE = 5;
    size_type capacity_size; 
    size_type count_elements; 
    value_type* elements;     

public:
    Stack(size_type n = MIN_SIZE) : capacity_size(n), count_elements(0) {
        elements = new value_type[capacity_size];
    }

    Stack(const Stack& other) : capacity_size(other.capacity_size), count_elements(other.count_elements) {
        elements = new value_type[capacity_size];
        for (size_type i = 0; i < count_elements; ++i) elements[i] = other.elements[i];
    }

    ~Stack() {
        delete[] elements;
        elements = nullptr;
    }

    Stack& operator=(const Stack& other) {
        if (this != &other) {
            delete[] elements;
            capacity_size = other.capacity_size;
            count_elements = other.count_elements;
            elements = new value_type[capacity_size];
            for (size_type i = 0; i < count_elements; ++i) elements[i] = other.elements[i];
        }
        return *this;
    }

    iterator begin() { return elements; }
    const_iterator begin() const { return elements; }
    iterator end() { return elements + count_elements; }
    const_iterator end() const { return elements + count_elements; }
    size_type size() const { return count_elements; }
    size_type capacity() const { return capacity_size; }
    bool empty() const { return count_elements == 0; }

    void resize(size_type new_size) {
        if (new_size > capacity_size) {
            value_type* new_data = new value_type[new_size];
            for (size_type i = 0; i < count_elements; ++i) new_data[i] = elements[i];
            delete[] elements;
            elements = new_data;
            capacity_size = new_size;
        }
    }

    void push(const value_type& value) {
        if (count_elements == capacity_size) resize(capacity_size * 2);
        elements[count_elements++] = value;
    }

    void pop() {
        if (empty()) throw std::out_of_range("Stack<T>::pop(): stack is empty");
        count_elements--;
    }

    reference top() {
        if (empty()) throw std::out_of_range("Stack<T>::top(): stack is empty");
        return elements[count_elements - 1];
    }

    void clear() { count_elements = 0; }

    friend std::istream& operator>>(std::istream& in, Stack<T>& s) {
        value_type val;
        in >> val;
        s.push(val);
        return in;
    }

    friend std::ostream& operator<< <T>(std::ostream& out, const Stack<T>& s);
};

template <typename T>
std::ostream& operator<<(std::ostream& out, const Stack<T>& s) {
    if (s.empty()) {
        out << "Stack is empty";
    }
    else {
        out << "[ ";
        for (std::size_t i = 0; i < s.count_elements; ++i) {
            out << s.elements[i] << (i == s.count_elements - 1 ? "" : ", ");
        }
        out << " ]";
    }
    return out;
}